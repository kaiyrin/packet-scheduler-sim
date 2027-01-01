#include <iostream> //for printing to the console
#include <vector> //like a list, but with random access
#include <algorithm> //for std::min
#include <iomanip> //for printing in a table

/// A phone that is downloading data from the station.
struct Phone {
    int waiting;       // KB not yet received
    std:: vector<int> signal; //KB fits into each slot, repeted when it ends
    int kbPerSlot = 0;     // KB that fit in one slot, depends on signal quality
    int received = 0;  // KB received so far
};

/// The rules the station can use to choose a phone.
enum class Scheduler { RoundRobin, BestSignal, ProportionalFair };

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
        double score = static_cast<double>(phones[i].kbPerSlot) / (phones[i].received + 1); // + 1 avoids dividing by zero at the start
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
    int next = 0; //phone turn it is in the next slot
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
        int canSend = phone.kbPerSlot; // The last piece can be smaller than what fits in the slot.
        int sent = std::min(canSend, phone.waiting);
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
        sumOfSquares += phone.received * phone.received;
    }
    if (sumOfSquares == 0.0) {
        return 1.0;  // nobody received anything, and we can't divide by 0
    }
    return (sum * sum) / (phones.size() * sumOfSquares);
}



/// Prints a table with the result for each phone.
void printSummary(const std::vector<Phone>& phones, int totalKBReceived) {
    std::cout << std::setw(5) << "Phone"
              << std::setw(15) << "Received (KB)"
              << std::setw(14) << "Waiting (KB)" << "\n";

    int count = phones.size();
    for (int i = 0; i < count; ++i) {
        std::cout << std::setw(5) << i
                  << std::setw(15) << phones[i].received
                  << std::setw(14) << phones[i].waiting << "\n";
    }
    std::cout << "Total: " << totalKBReceived << " KB\n";
    std::cout << "Fairness: " << std::fixed << std::setprecision(2)
              << calculateFairness(phones) << "\n";
}

int main() {
    const std::vector<Phone> startPhones{
        {100, {3, 5, 1, 3}}, {100, {1, 2, 4, 1}}, {100, {4, 4, 3, 5}}}; // {waiting, {signal in slots 0, 1, 2, 3}}
    std::cout << "Round robin\n";
    std::vector<Phone> phonesA = startPhones;  // a fresh copy
    int totalA = simulateStation(phonesA, Scheduler::RoundRobin, 12);
    printSummary(phonesA, totalA);

    std::cout << "\nBest signal\n";
    std::vector<Phone> phonesB = startPhones;  // another fresh copy
    int totalB = simulateStation(phonesB, Scheduler::BestSignal, 12);
    printSummary(phonesB, totalB);

    std::cout << "\nProportional fair\n";
    std::vector<Phone> phonesC = startPhones;  // another fresh copy
    int totalC = simulateStation(phonesC, Scheduler::ProportionalFair, 12);
    printSummary(phonesC, totalC);

    return 0;
}

