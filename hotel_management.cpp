#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_ROOMS = 6;
const double TAX_RATE = 0.12;

class HotelException {
    string message;
public:
    HotelException(const string& msg) : message(msg) {}
    string what() const { return message; }
};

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

class Hotel {
    Room* rooms[MAX_ROOMS];
    Guest guests[MAX_ROOMS];

    int findRoomIndex(int roomNum) const {
        for (int i = 0; i < MAX_ROOMS; i++) {
            if (rooms[i]->getRoomNumber() == roomNum) {
                return i;
            }
        }
        return -1;
    }

    void saveBookingToFile(int idx, const string& action, double totalBill = 0.0) const {
        ofstream fout("bookings.txt", ios::app);
        if (!fout) {
            throw HotelException("Error: Unable to open bookings.txt for writing.");
        }

        fout << action << " | Room: " << rooms[idx]->getRoomNumber()
             << " (" << rooms[idx]->getRoomType() << ")"
             << " | Guest: " << guests[idx].getName()
             << " | Phone: " << guests[idx].getPhone()
             << " | Nights: " << guests[idx].getNights();

        if (action == "CHECK-OUT") {
            fout << " | Final Bill (incl. 12% GST): Rs. " << fixed << setprecision(2) << totalBill;
        }
        fout << endl;
        fout.close();
    }

public:
    Hotel() {
        rooms[0] = new Room(101, 1500.0);
        rooms[1] = new Room(102, 1500.0);
        rooms[2] = new ACRoom(201, 1500.0, 700.0);
        rooms[3] = new ACRoom(202, 1500.0, 700.0);
        rooms[4] = new SuiteRoom(301, 1500.0, 700.0, 1800.0);
        rooms[5] = new SuiteRoom(302, 1500.0, 700.0, 1800.0);
    }

    ~Hotel() {
        for (int i = 0; i < MAX_ROOMS; i++) {
            delete rooms[i];
        }
    }

    void showAvailability() const {
        cout << "\n-------------------- ROOM AVAILABILITY --------------------\n";
        cout << left << setw(10) << "Room No"
             << setw(18) << "Room Type"
             << setw(14) << "Rate/Night"
             << "Status" << endl;
        cout << "-----------------------------------------------------------\n";
        for (int i = 0; i < MAX_ROOMS; i++) {
            rooms[i]->displayDetails();
        }
        cout << "-----------------------------------------------------------\n";
    }

    void bookRoom() {
        int roomNum, nights;
        string name, phone;

        cout << "\nEnter Room Number to book (101, 102, 201, 202, 301, 302): ";
        cin >> roomNum;

        int idx = findRoomIndex(roomNum);
        if (idx == -1) {
            throw HotelException("Invalid room number! Room does not exist.");
        }
        if (rooms[idx]->getStatus()) {
            throw HotelException("Room is already booked! Please choose an available room.");
        }

        cin.ignore();
        cout << "Enter Guest Name: ";
        getline(cin, name);
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        cout << "Enter Number of Nights: ";
        cin >> nights;

        if (nights <= 0) {
            throw HotelException("Invalid duration! Number of nights must be at least 1.");
        }

        rooms[idx]->setBooked(true);
        guests[idx].setDetails(name, phone, nights);
        saveBookingToFile(idx, "BOOKED");

        cout << "\nBooking confirmed for " << name << " in "
             << rooms[idx]->getRoomType() << " #" << roomNum << ".\n";
        cout << "Booking record appended to bookings.txt.\n";
    }

    void checkOutRoom() {
        int roomNum;
        cout << "\nEnter Room Number for Check-Out: ";
        cin >> roomNum;

        int idx = findRoomIndex(roomNum);
        if (idx == -1) {
            throw HotelException("Invalid room number! Room does not exist.");
        }
        if (!rooms[idx]->getStatus()) {
            throw HotelException("Room is currently vacant! Cannot perform check-out.");
        }

        int nights = guests[idx].getNights();
        double subtotal = rooms[idx]->tariff(nights);
        double tax = subtotal * TAX_RATE;
        double grandTotal = subtotal + tax;

        cout << "\n====================== FINAL INVOICE ======================\n";
        cout << "Guest Name   : " << guests[idx].getName() << endl;
        cout << "Phone Number : " << guests[idx].getPhone() << endl;
        cout << "Room Number  : " << rooms[idx]->getRoomNumber()
             << " (" << rooms[idx]->getRoomType() << ")" << endl;
        cout << "Stay Duration: " << nights << " night(s)" << endl;
        cout << "-----------------------------------------------------------\n";
        cout << fixed << setprecision(2);
        rooms[idx]->printChargeBreakdown(nights);
        cout << "-----------------------------------------------------------\n";
        cout << "Subtotal          : Rs. " << subtotal << endl;
        cout << "GST (12%)         : Rs. " << tax << endl;
        cout << "TOTAL PAYABLE     : Rs. " << grandTotal << endl;
        cout << "===========================================================\n";

        saveBookingToFile(idx, "CHECK-OUT", grandTotal);

        rooms[idx]->setBooked(false);
        guests[idx].clear();
        cout << "Room #" << roomNum << " is now released and available.\n";
    }

    void viewBookingLogs() const {
        ifstream fin("bookings.txt");
        if (!fin) {
            cout << "\nNo booking records found yet (bookings.txt does not exist).\n";
            return;
        }

        cout << "\n------------------- BOOKING LOGS (bookings.txt) -------------------\n";
        string line;
        while (getline(fin, line)) {
            cout << line << endl;
        }
        cout << "-------------------------------------------------------------------\n";
        fin.close();
    }
};

int main() {
    Hotel hotel;
    int choice;

    do {
        cout << "\n===== HOTEL ROOM BOOKING & TARIFF ENGINE =====\n";
        cout << "1. Show Room Availability\n";
        cout << "2. Book a Room\n";
        cout << "3. Check-Out & Generate Invoice\n";
        cout << "4. View Booking History (bookings.txt)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        try {
            switch (choice) {
                case 1: hotel.showAvailability(); break;
                case 2: hotel.bookRoom(); break;
                case 3: hotel.checkOutRoom(); break;
                case 4: hotel.viewBookingLogs(); break;
                case 5: cout << "Exiting system. Goodbye!\n"; break;
                default: cout << "Invalid choice. Please select 1-5.\n";
            }
        } catch (const HotelException& e) {
            cout << "\n[EXCEPTION] " << e.what() << endl;
        }
    } while (choice != 5);

    return 0;
}