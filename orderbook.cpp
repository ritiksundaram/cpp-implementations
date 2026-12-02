#include <map>
#include <iostream>
#include <optional>
#include <functional>
#include <unordered_map>
#include <list>
using Price = int;
using Quantity = int;
using OrderID = int;

enum class Side{Buy, Sell};

struct OrderInfo{
    Side side;
    Price price;
};

struct RestingOrder{
    OrderID id;
    Quantity quantity;
};

struct Level{
    Quantity total = 0;
    std::list<RestingOrder> orders;
};

class OrderBook{
    private:
        std::map<Price, Level, std::greater<Price>> bids;
        std::map<Price, Level> asks;
        std::unordered_map<OrderID, OrderInfo> orders;

    public:
        void add(OrderID id, Side side, Price price, Quantity quantity){
            orders[id] = {side, price};
            if (side == Side::Buy){
                bids[price].orders.push_back({id, quantity});
                bids[price].total+=quantity;
            }
            else{
                asks[price].orders.push_back({id, quantity});
                asks[price].total+=quantity;
            }
        }

        /*void cancel(OrderID id){
            auto it = orders.find(id);
            if (it==orders.end()){
                return;
            }
            OrderInfo info = it->second;
            Side side = info.side;
            Price price = info.price;
            if (side == Side::Buy){
                Level& level = bids[price];
                for (auto pos = level.orders.begin(); pos!=level.orders.end(); ++pos){
                    if (pos->id == id){
                        level.total -= pos->quantity;
                        level.orders.erase(pos);
                        break;
                    }
                }
                if (level.orders.empty()){
                    bids.erase(price);
                }
            }
            else{
                Level& level = asks[price];
                for (auto pos = level.orders.begin(); pos != level.orders.end(); pos++){
                    if (pos->id == id){
                        level.total -= pos->quantity;
                        level.orders.erase(pos);
                        break;
                    }
                }
                if (level.orders.empty()){
                    asks.erase(price);
                }
            }
            orders.erase(id);
        } */





        //find if the ID exists if not return
        //if it exists we find which side its in bid or sell
        //after we find the side we search the price to find its level
        //after we find the level we iterate through and then delete the total by the price
        //after we delete the node
        //after we delete it from orders

        void cancel(OrderID id){
            auto it = orders.find(id);
            if (it == orders.end()){
                return;
            }
            Side side = it->second.side;
            Price price = it->second.price;
            if (side == Side::Buy){
                Level& level = bids[price];
                for (auto pos = level.orders.begin(); pos != level.orders.end(); pos++){
                    if (pos->id == id){
                        level.total -= pos->quantity;
                        level.orders.erase(pos);
                        break;
                    }
                }
                if (level.orders.empty()){
                    bids.erase(price);
                }
            }
            else{
                Level& level = asks[price];
                for (auto pos = level.orders.begin(); pos != level.orders.end(); pos++){
                    if (pos->id == id){
                        level.total -= pos->quantity;
                        level.orders.erase(pos);
                        break;
                    }
                }
                if (level.orders.empty()){
                    asks.erase(price);
                }
            }
            orders.erase(id);
        }

        std::optional<Price> bestBid() const{
            if (bids.empty()){
                return std::nullopt;
            }
            return bids.begin()->first;
        }
        std::optional<Price> bestAsk() const{
            if (asks.empty()){
                return std::nullopt;
            }
            return asks.begin()->first;
        }
        Quantity volumeAt(Side side, Price price) const{
            if (side == Side::Buy){
                auto it = bids.find(price);
                if (it == bids.end()){
                    return 0;
                }
                return it->second.total;
            }
            else{
                auto it = asks.find(price);
                if (it == asks.end()){
                    return 0;
                }
                return it->second.total;
            }
        }
    
        void modify(OrderID id, Quantity newQuantity){
            if (newQuantity <= 0){
                cancel(id);
                return;
            }
            auto it = orders.find(id);
            if (it == orders.end()){
                return;
            }
            Side side = it->second.side;
            if (side == Side::Buy){
                Level& level = bids[it->second.price];
                for (auto pos = level.orders.begin(); pos != level.orders.end(); pos++){
                    if (pos->id == id){
                        Quantity difference = pos->quantity - newQuantity;
                        level.total -= difference;
                        pos->quantity = newQuantity;
                        return;
                    }
                }
            }
            else{
                Level& level = asks[it->second.price];
                for (auto pos = level.orders.begin(); pos != level.orders.end(); pos++){
                    if (pos->id == id){
                        Quantity difference = pos->quantity - newQuantity;
                        level.total -= difference;
                        pos->quantity = newQuantity;
                        return;
                    }
                }
            }
        }
};      

void show(const std::optional<Price>& p) {
    if (p) {
        std::cout << *p;
    } else {
        std::cout << "none";
    }
}
int main() {
    OrderBook book;
    book.add(1, Side::Buy, 100, 50);
    book.add(2, Side::Buy, 101, 30);
    book.add(3, Side::Buy, 100, 20);
    book.add(4, Side::Sell, 103, 40);
    book.add(5, Side::Sell, 102, 10);

    show(book.bestBid()); std::cout << " ";
    show(book.bestAsk()); std::cout << " ";
    std::cout << book.volumeAt(Side::Buy, 100) << "\n";

    book.cancel(2);
    book.cancel(1);
    book.cancel(99);

    show(book.bestBid()); std::cout << " ";
    std::cout << book.volumeAt(Side::Buy, 100) << " ";
    std::cout << book.volumeAt(Side::Buy, 101) << "\n";

    book.cancel(3);
    show(book.bestBid()); std::cout << "\n";

    book.add(6, Side::Buy, 160, 50);
    book.add(7, Side::Buy, 80, 140);
    book.modify(7, 60);
    book.modify(6, 0);
    std::cout << book.volumeAt(Side::Buy, 160) << " ";
    std::cout << book.volumeAt(Side::Buy, 80) << "\n";

    OrderBook b;
    b.add(1, Side::Buy, 100, 50);
    b.add(2, Side::Buy, 100, 20);
    b.modify(1, 1000);
    std::cout << b.volumeAt(Side::Buy, 100) << "\n";
    b.modify(99, 10);
    std::cout << b.volumeAt(Side::Buy, 100) << "\n";
    b.modify(2, 80);
    b.cancel(2);
    std::cout << b.volumeAt(Side::Buy, 100) << "\n";
};