#include <iostream>
struct Phone {
    int waiting;
    int speed;
};
int main() {
    Phone phone{10, 3};  //data that the station is waiting to be sent
                         // station that can send 3kb in one slot

    for (int slot = 0; slot < 4; ++slot) {
        int sent = std::min(phone.speed, phone.waiting);
        phone.waiting = phone.waiting - sent;
        std::cout << "Slot " << slot << ": sent " << sent << ", waiting " << phone.waiting << "\n";
    }

    return 0;
}