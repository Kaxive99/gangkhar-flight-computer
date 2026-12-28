
#include <iostream>

class TripComputer {

    public:
        explicit TripComputer(float fuelLiters, float tankCapacity) : fL(fuelLiters), tC(tankCapacity) {}
        enum class FuelLevel {High, Ok, Low};
        void drive(float km) {
            fuelUsed = (km / 100) * avgConsumption;
            if (fuelUsed > fL) {
                std::cout << "Not enough fuel" << "\n";
                return;
            }

            fL -= fuelUsed;
            range = (fL / avgConsumption) * 100;
            float percent = fL / tC * 100;
            if (percent > 80.0f) {
                levels = FuelLevel::High;
            } else if (percent < 80.0f && percent > 20.0f) {
                levels = FuelLevel::Ok;
            } else {levels = FuelLevel::Low;}
            ecuMessage();
        }

        float getFuelLeft() const {return fL;}
        float getRangeLeft() const {return range;}

        void ecuMessage() {
            if (range <= 100) {
                std::cout << "Trip A | Fuel left: " << getFuelLeft() << "L. "<< level() << ". Range: " << int(getRangeLeft()) << ". Please refuell" << "\n";
            } else {
            std::cout << "Trip A | Fuel left: " << getFuelLeft() << "L. "<< level() << ". Range: " << int(getRangeLeft()) << "\n";
            }
        }

    const char* level() {
            switch (levels) {
                case FuelLevel::High:
                    return "Fuel level: High";
                case FuelLevel::Ok:
                    return "Fuel level: Ok";
                case FuelLevel::Low:
                    return  "Fuel level: Low";
            }
        }


private:
    float range;
    float fuelUsed = 0.0f;
    float fL;
    float tC;
    float avgConsumption = 8.6f;
    FuelLevel levels = FuelLevel::Ok;
};


int main () {

    TripComputer trip(70, 120);

    trip.drive(550);
    trip.drive(150);
    trip.drive(75);
    trip.drive(38.9);
    trip.drive(38.9);

}