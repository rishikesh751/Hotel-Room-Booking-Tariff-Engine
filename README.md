# Hotel Room Booking & Tariff Engine

## 1. Project Overview

The **Hotel Room Booking & Tariff Engine** is a menu-driven application
developed using C++. It manages hotel room bookings, checks room
availability, calculates room tariffs, generates invoices, and maintains
booking history.

The project demonstrates Object-Oriented Programming (OOP) concepts such
as inheritance, polymorphism, encapsulation, and exception handling. It
also uses file handling to store booking records in a text file.

## 2. Objectives

-   Manage hotel room availability.
-   Book rooms for guests.
-   Calculate room charges according to room type and number of nights.
-   Generate invoices with 12% GST.
-   Maintain booking records using file handling.
-   Demonstrate C++ OOP concepts.

## 3. Technologies Used

-   **Programming Language:** C++
-   **Compiler:** GCC / G++
-   **Code Editor:** Visual Studio Code
-   **Libraries:** `iostream`, `fstream`, `iomanip`, `string`
-   **Concepts:** OOP, inheritance, polymorphism, exception handling,
    and file handling.

## 4. Room Categories and Tariffs

  Room Type       Room Numbers     Charges Per Night
  --------------- -------------- -------------------
  Standard Room   101, 102                 Rs. 1,500
  AC Room         201, 202                 Rs. 2,200
  Suite Room      301, 302                 Rs. 4,000

**Additional charges:** - AC and power charge: Rs. 700 per night. -
Lounge and butler service: Rs. 1,800 per night for Suite Rooms. - GST:
12% of the subtotal.

## 5. Main Features

1.  **Show Room Availability:** Displays room numbers, categories,
    rates, and booking status.
2.  **Book a Room:** Accepts the guest's name, phone number, room
    number, and number of nights.
3.  **Check-Out and Generate Invoice:** Calculates room charges, GST,
    and the final payable amount.
4.  **View Booking History:** Displays booking and checkout records
    stored in `bookings.txt`.
5.  **Exception Handling:** Handles invalid room numbers, already-booked
    rooms, checkout of vacant rooms, and invalid stay duration.

## 6. Object-Oriented Programming Concepts

-   **Classes and Objects:** `Guest`, `Room`, `ACRoom`, `SuiteRoom`, and
    `Hotel` organize the program.
-   **Encapsulation:** Data members are private or protected and are
    accessed through member functions.
-   **Inheritance:** `ACRoom` inherits from `Room`, and `SuiteRoom`
    inherits from `ACRoom`.
-   **Polymorphism:** Virtual functions such as `tariff()`,
    `getRoomType()`, and `printChargeBreakdown()` are overridden in
    derived classes.
-   **Constructors:** Initialize room and guest information.
-   **Destructor:** Releases dynamically allocated room objects.
-   **Exception Handling:** `HotelException` is used with `throw`,
    `try`, and `catch` to handle errors.
-   **File Handling:** `ofstream` writes booking records and `ifstream`
    reads booking history.

## 7. File Handling

The program uses a text file named `bookings.txt`.

-   Booking details are appended when a room is booked.
-   Checkout details and the final bill are appended when a guest checks
    out.
-   The booking history option displays the records stored in the file.
-   Existing records are preserved because the file is opened in append
    mode.

## 8. How to Compile and Run

### Requirements

-   A C++ compiler such as GCC/G++.
-   Visual Studio Code or another code editor (optional).

### Steps

1.  Save the source code as `hotel.cpp`.
2.  Open a terminal in the project folder.
3.  Compile the program:

``` bash
g++ hotel.cpp -o hotel
```

4.  Run it on Windows:

``` powershell
.\hotel.exe
```

On Linux:

``` bash
./hotel
```

## 9. Main Menu

When the program runs, it displays the following menu:

``` text
===== HOTEL ROOM BOOKING & TARIFF ENGINE =====
1. Show Room Availability
2. Book a Room
3. Check-Out & Generate Invoice
4. View Booking History (bookings.txt)
5. Exit
Enter your choice:
```

## 10. Sample Bill Calculation

For a guest staying in a Suite Room for 2 nights:

  Description                    Calculation          Amount
  --------------------------- -------------- ---------------
  Base room charge                 1,500 × 2       Rs. 3,000
  AC and power charge                700 × 2       Rs. 1,400
  Lounge and butler service        1,800 × 2       Rs. 3,600
  **Subtotal**                                 **Rs. 8,000**
  GST (12%)                     8,000 × 0.12         Rs. 960
  **Total payable**                            **Rs. 8,960**

## 11. Limitations

-   The system supports a maximum of 6 rooms.
-   A room can have only one active booking at a time.
-   Guest details are maintained in memory while the program is running.
-   Booking history is stored in a text file.
-   The project does not include a graphical user interface or database.

## 12. Future Scope

-   Add more rooms and room categories.
-   Integrate a database such as MySQL.
-   Add online payment functionality.
-   Develop a graphical user interface.
-   Add guest login and administrator functionality.

## 13. Conclusion

The Hotel Room Booking & Tariff Engine is a C++ application that
demonstrates the practical use of Object-Oriented Programming, exception
handling, and file handling. It provides basic hotel management features
such as room booking, availability checking, tariff calculation, invoice
generation, and booking history management.
