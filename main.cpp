#include <algorithm>
#include <iostream>
#include <vector>

/// A phone that is downloading data from the station.
struct Phone
{
    int waiting; // KB not yet received
    int speed;   // KB the station can send to this phone per slot
};

/**
 * @brief Chooses the phone that gets the next slot (round robin).
 *
 * Phones with no data waiting are skipped.
 *
 * @param phones All phones connected to the station.
 * @param start  Index of the phone to check first.
 * @return Index of the chosen phone, or -1 if no phone has data waiting.
 */
int pickPhone(const std::vector<Phone> &phones, int start)
{
    int count = phones.size();
    for (int i = 0; i < count; ++i)
    {
        int candidate = (start + i) % count; // go back to 0 after the last phone
        if (phones[candidate].waiting > 0)
        {
            return candidate;
        }
    }
    return -1;
}

int main()
{
    // Each phone: {waiting, speed}
    std::vector<Phone> phones{{10, 3}, {6, 2}, {8, 4}};

    int next = 0; // phone to check first in the next slot
    for (int slot = 0; slot < 12; ++slot)
    {
        int turn = pickPhone(phones, next);
        if (turn == -1)
        {
            std::cout << "All done after " << slot << " slots\n";
            break;
        }
        Phone &phone = phones[turn];

        // The last piece can be smaller than the phone's speed.
        int sent = std::min(phone.speed, phone.waiting);
        phone.waiting = phone.waiting - sent;
        std::cout << "Slot " << slot << ": phone " << turn
                  << ", sent " << sent
                  << ", waiting " << phone.waiting << "\n";

        next = turn + 1;
    }

    return 0;
}