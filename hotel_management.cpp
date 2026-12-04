#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_ROOMS = 6;

class Guest {
    string name;
    string phone;
    int nights;
    bool active;

public:
    Guest() : name(""), phone(""), nights(0), active(false) {}

    void setDetails(const string& n, const string& p, int nts) {
        name = n;
        phone = p;
        nights = nts;
        active = true;
    }

    void clear() {
        name = "";
        phone = "";
        nights = 0;
        active = false;
    }

    string getName() const { return name; }
    string getPhone() const { return phone; }
    int getNights() const { return nights; }
    bool isActive() const { return active; }
};

class Room {
protected:
    int roomNumber;
    double baseRate;
    bool isBooked;

public:
    Room(int num = 0, double rate = 1500.0)
        : roomNumber(num), baseRate(rate), isBooked(false) {}

    virtual ~Room() {}

    int getRoomNumber() const { return roomNumber; }
    bool getStatus() const { return isBooked; }
    void setBooked(bool status) { isBooked = status; }

    virtual string getRoomType() const {
        return "Standard Room";
    }

    virtual double tariff(int nights) const {
        return baseRate * nights;
    }

    virtual void displayDetails() const {
        cout << left << setw(10) << roomNumber
             << setw(18) << getRoomType()
             << "Rs. " << setw(10) << fixed << setprecision(2) << tariff(1)
             << (isBooked ? "Booked" : "Available") << endl;
    }

    virtual void printChargeBreakdown(int nights) const {
        cout << "  Base Room Charge (" << nights << " nights @ Rs. "
             << baseRate << "): Rs. " << baseRate * nights << endl;
    }
};

class ACRoom : public Room {
protected:
    double acPowerCharge;

public:
    ACRoom(int num = 0, double rate = 1500.0, double acCharge = 700.0)
        : Room(num, rate), acPowerCharge(acCharge) {}

    string getRoomType() const override {
        return "AC Room";
    }

    double tariff(int nights) const override {
        return Room::tariff(nights) + (acPowerCharge * nights);
    }

    void printChargeBreakdown(int nights) const override {
        Room::printChargeBreakdown(nights);
        cout << "  AC & Power Charge (" << nights << " nights @ Rs. "
             << acPowerCharge << "): Rs. " << acPowerCharge * nights << endl;
    }
};

class SuiteRoom : public ACRoom {
    double loungeAndButlerCharge;

public:
    SuiteRoom(int num = 0, double rate = 1500.0, double acCharge = 700.0, double suiteCharge = 1800.0)
        : ACRoom(num, rate, acCharge), loungeAndButlerCharge(suiteCharge) {}

    string getRoomType() const override {
        return "Suite Room";
    }

    double tariff(int nights) const override {
        return ACRoom::tariff(nights) + (loungeAndButlerCharge * nights);
    }

    void printChargeBreakdown(int nights) const override {
        ACRoom::printChargeBreakdown(nights);
        cout << "  Lounge & Butler Service (" << nights << " nights @ Rs. "
             << loungeAndButlerCharge << "): Rs. " << loungeAndButlerCharge * nights << endl;
    }
};

int main() {
    Room* rooms[3];
    rooms[0] = new Room(101, 1500.0);
    rooms[1] = new ACRoom(201, 1500.0, 700.0);
    rooms[2] = new SuiteRoom(301, 1500.0, 700.0, 1800.0);

    cout << "Testing Multilevel Inheritance & Polymorphic Tariffs:\n";
    for (int i = 0; i < 3; i++) {
        rooms[i]->displayDetails();
        delete rooms[i];
    }
    return 0;
}