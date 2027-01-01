# Packet Scheduler Simulator

A study project of C++ simulator of a station that sends data to several phones. 
In each time slot, a scheduler chooses which phone to serve.

The project explores how different scheduling rules affect the total
data sent and how fairly it is shared, when signal quality changes
over time. I am building it step by step to practise modern C++,
software testing and the basics of mobile networks.
## Schedulers
- **Round robin:** phones take turns.
- **Best signal:** the phone with the best signal goes first.
- **Proportional fair:** balances the signal now with data already received.

## Results (3 phones, 100 KB each, changing signal)
| Scheduler | Sent in 12 slots | Slots until all are done |
|---|---|---|
| Round robin | 36 KB | 118 |
| Best signal | 54 KB | 82 |
| Proportional fair | 53 KB | 81 |

If one phone always has a weak signal, best signal gives it 0 KB
in 12 slots, while proportional fair gives it 8 KB.

## Build and run
```
clang++ -std=c++20 -Wall -Wextra main.cpp -o app
./app
```

## Current limits
- Signals are short fixed lists, not real measurements.
- One phone is served per slot.

## Next steps
- Automatic tests
- Input from a file