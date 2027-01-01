#include "scheduler.h"

#include <algorithm>  //for std::min
#include <iostream>   //for printing to the console
#include <vector>     //like a list, but with random access

/**
 * @brief Scheduler 1: phones take turns (round robin).
 * @return Index of the chosen phone, or -1 if no phone has data waiting.
 */
int pickRoundRobin(const std::vector<Phone>& phones, int start) {
    int count = phones.size();
    for (int i = 0; i < count; ++i) {
        int candidate = (start + i) % count;  // go back to 0 after the last phone
        if (phones[candidate].waiting > 0) {
            return candidate;
        }
    }
    return -1;
}

/**
 * @brief Scheduler 2: the phone with the best signal goes first.
 */
int pickBestSignal(const std::vector<Phone>& phones) {
    int best = -1;
    int bestSignal = 0;
    int count = phones.size();
    for (int i = 0; i < count; ++i) {
        if (phones[i].waiting > 0 && phones[i].kbPerSlot > bestSignal) {
            best = i;
            bestSignal = phones[i].kbPerSlot;
        }
    }
    return best;
}

/**
 * @brief Scheduler 3: balances a good signal now with data already received.
 */
int pickProportionalFair(const std::vector<Phone>& phones) {
    int best = -1;
    double bestScore = 0.0;
    int count = phones.size();
    for (int i = 0; i < count; ++i) {
        double score = static_cast<double>(phones[i].kbPerSlot) /
                       (phones[i].received + 1);  // + 1 avoids dividing by zero at the start
        if (phones[i].waiting > 0 && score > bestScore) {
            best = i;
            bestScore = score;
        }
    }
    return best;
}

/// Sets each phone's kbPerSlot to its signal in this slot.
void updateSignals(std::vector<Phone>& phones, int slot) {
    for (Phone& phone : phones) {
        int position = slot % phone.signal.size();  // start again after the last value
        phone.kbPerSlot = phone.signal[position];
    }
}

/**
 * @brief Simulate a station that serves phones in slots.
 */
int simulateStation(std::vector<Phone>& phones, Scheduler scheduler, int slots) {
    int next = 0;  // phone turn it is in the next slot
    int totalKBReceived = 0;
    for (int slot = 0; slot < slots; ++slot) {
        updateSignals(phones, slot);
        int turn = -1;
        if (scheduler == Scheduler::RoundRobin) {
            turn = pickRoundRobin(phones, next);
        } else if (scheduler == Scheduler::BestSignal) {
            turn = pickBestSignal(phones);
        } else if (scheduler == Scheduler::ProportionalFair) {
            turn = pickProportionalFair(phones);
        }

        if (turn == -1) {
            std::cout << "All done after " << slot << " slots\n";
            break;
        }

        Phone& phone = phones[turn];
        int canSend = phone.kbPerSlot;
        int sent = std::min(
            canSend, phone.waiting);  // the last piece can be smaller than what fits in the slot
        phone.waiting -= sent;
        phone.received += sent;
        totalKBReceived += sent;

        next = turn + 1;
    }
    return totalKBReceived;
}
/**
 * @brief Jain = 1 / (1 + CV²)
 * where CV is the coefficient of variation.
 */
double calculateFairness(const std::vector<Phone>& phones) {
    double sum = 0.0;
    double sumOfSquares = 0.0;
    for (const Phone& phone : phones) {
        sum += phone.received;
        sumOfSquares += static_cast<double>(phone.received) * phone.received;
    }
    if (sumOfSquares == 0.0) {
        return 1.0;  // nobody received anything, and we can't divide by 0
    }
    return (sum * sum) / (phones.size() * sumOfSquares);
}
