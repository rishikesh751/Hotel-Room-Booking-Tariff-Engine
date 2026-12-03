#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_ROOMS = 6;

// Guest Class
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

// Level 1: Base Class - Standard Room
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

int main() {
    Room r1(101, 1500.0);
    cout << "Testing Base Room Setup:\n";
    r1.displayDetails();
    return 0;
}