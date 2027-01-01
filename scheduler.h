#pragma once //to read once

#include <vector>

/// A phone that is downloading data from the station.
struct Phone {
    int waiting;       // KB not yet received
    std::vector<int> signal; //KB fits into each slot, repeted when it ends
    int kbPerSlot = 0;     // KB that fit in one slot, depends on signal quality
    int received = 0;  // KB received so far
};

/// The rules the station can use to choose a phone.
enum class Scheduler {
    RoundRobin, 
    BestSignal, 
    ProportionalFair 
};


int pickRoundRobin(const std::vector<Phone>& phones, int start);
int pickBestSignal(const std::vector<Phone>& phones);
int pickProportionalFair(const std::vector<Phone>& phones);
void updateSignals(std::vector<Phone>& phones, int slot);
int simulateStation(std::vector<Phone>& phones, Scheduler scheduler, int slots);
double calculateFairness(const std::vector<Phone>& phones); 
