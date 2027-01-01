#include <iomanip>
#include <iostream>
#include <vector>

#include "scheduler.h"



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

