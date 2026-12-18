# Order Book Engine (C++)

A simple limit order book matching engine.

## Features
- Add buy and sell limit orders
- Price-time priority matching (best price first, then earliest order)
- Cancel orders
- Partial fills

## Build and run
```
g++ -std=c++17 -O2 order_book.cpp -o order_book
./order_book
```

## Design
- `std::map` keeps price levels sorted (bids high to low, asks low to high)
- A `std::deque` at each price level preserves time priority
- Prices are integers, not floats, to avoid rounding errors

## Roadmap
- [ ] Benchmark (orders per second, latency)
- [ ] O(1) cancel
- [ ] Market orders
- [ ] Memory pool
