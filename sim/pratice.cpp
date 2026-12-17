#include <iostream>
#include <cmath>

enum class BatteryState { Ok, Low, Empty };

const float BatteryOk = 20.0f;
const float BatteryEmpty = 0.0f;

class Battery {
public:
    explicit Battery(float capacityMah) : batteryCapacity(capacityMah) {}

    void use(float mah) {
        usedMah += mah;
    }

    float percentLeft() const {
         return ((batteryCapacity - usedMah) / batteryCapacity * 100);
    }

    BatteryState state() const {
        float percentage = percentLeft();
        if (percentage >= BatteryOk) {
            return BatteryState::Ok;
        } else if (percentage > BatteryEmpty) {
            return BatteryState::Low;
        } else return BatteryState::Empty;
    }

private:
    const float batteryCapacity;
    float usedMah = 0.0f;
};

int main() {

    Battery battery(25000.0f);
    battery.use(25000.0f);
    std::cout<< battery.percentLeft() << "%\n";

    BatteryState state = battery.state();

    switch (state) {
        case BatteryState::Ok : std::cout << "Battery level is ok" << "\n"; break;
        case BatteryState::Low : std::cout << "Battery level is Low" << "\n"; break;
        case BatteryState::Empty : std::cout << "Battery is empty" << "\n"; break;
    }
}
