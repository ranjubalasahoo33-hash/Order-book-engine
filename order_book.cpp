
  // Order Book Engine v1
// Rule: best price pehle, same price par jo pehle aaya wo pehle match hoga.
#include <iostream>
#include <map>
#include <deque>
#include <unordered_map>
#include <vector>
#include <cassert>
#include <functional>

enum class Side { Buy, Sell };

struct Order {
    long id;
    Side side;
    long price;
    long qty;
};

struct Trade {
    long buy_id, sell_id, price, qty;
};

class OrderBook {
public:
    std::map<long, std::deque<Order>, std::greater<long>> bids;
    std::map<long, std::deque<Order>> asks;
    std::unordered_map<long, std::pair<Side, long>> index;

    std::vector<Trade> add(Order o) {
        std::vector<Trade> trades;
        if (o.side == Side::Buy) match(o, asks, trades, true);
        else                     match(o, bids, trades, false);
        if (o.qty > 0) {
            if (o.side == Side::Buy) bids[o.price].push_back(o);
            else                     asks[o.price].push_back(o);
            index[o.id] = {o.side, o.price};
        }
        return trades;
    }

    bool cancel(long id) {
        auto it = index.find(id);
        if (it == index.end()) return false;
        auto [side, price] = it->second;
        if (side == Side::Buy) remove(bids, price, id);
        else                   remove(asks, price, id);
        index.erase(it);
        return true;
    }

private:
    template <class Book>
    void match(Order& o, Book& book, std::vector<Trade>& trades, bool isBuy) {
        while (o.qty > 0 && !book.empty()) {
            auto levelIt = book.begin();
            long bestPrice = levelIt->first;
            bool crosses = isBuy ? (bestPrice <= o.price) : (bestPrice >= o.price);
            if (!crosses) break;
            auto& queue = levelIt->second;
            while (o.qty > 0 && !queue.empty()) {
                Order& rest = queue.front();
                long q = std::min(o.qty, rest.qty);
                trades.push_back({isBuy ? o.id : rest.id,
                                  isBuy ? rest.id : o.id, bestPrice, q});
                o.qty -= q; rest.qty -= q;
                if (rest.qty == 0) { index.erase(rest.id); queue.pop_front(); }
            }
            if (queue.empty()) book.erase(levelIt);
        }
    }

    template <class Book>
    void remove(Book& book, long price, long id) {
        auto lvl = book.find(price);
        if (lvl == book.end()) return;
        auto& q = lvl->second;
        for (auto it = q.begin(); it != q.end(); ++it)
            if (it->id == id) { q.erase(it); break; }
        if (q.empty()) book.erase(lvl);
    }
};

int main() {
    OrderBook ob;

    assert(ob.add({1, Side::Sell, 100, 10}).empty());
    assert(ob.add({2, Side::Buy,   99, 10}).empty());

    auto t = ob.add({3, Side::Buy, 100, 4});
    assert(t.size() == 1 && t[0].qty == 4 && t[0].price == 100);

    ob.add({4, Side::Sell, 100, 5});
    t = ob.add({5, Side::Buy, 100, 8});
    assert(t.size() == 2 && t[0].sell_id == 1 && t[1].sell_id == 4);

    assert(ob.cancel(2) == true);
    assert(ob.cancel(2) == false);

    std::cout << "Saare tests pass\n";
    return 0;
}
