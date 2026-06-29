#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

class Room {
    private:
    int roomNumber;
    string roomType;
    double pricePerNight;
    bool isReserved;

    public:
    Room(int num, string type, double price) {
        roomNumber = num;
        roomType = type;
        pricePerNight = price;
        isReserved = false;
    }

    int getRoomNumber() const {
        return roomNumber;
    }
    string getRoomType() const {
        return roomType;
    }
    double getPricePerNight() const {
        return pricePerNight;
    }
    bool getReservationStatus() const { return isReserved; }

    void setReservationStatus(bool status) {
        isReserved = status;
    }

    void displayRoom() const {
        string status = isReserved ? "Reserved" : "Available";
        cout << left << setw(15) << roomNumber 
             << setw(15) << roomType 
             << setw(15) << pricePerNight 
             << setw(15) << status << endl;
    }
};

class Hotel {
    private:
    vector<Room> rooms;

    public:
    Hotel() {
        rooms.push_back(Room(101, "Single", 50.0));
        rooms.push_back(Room(102, "Single", 50.0));
        rooms.push_back(Room(103, "Double", 85.0));
        rooms.push_back(Room(104, "Double", 85.0));
    }

    void displayAllRooms() const {
        cout << "\n------------------------------------------------------------\n";
        cout << left << setw(15) << "Room Number" << setw(15) << "Type" << setw(15) << "Price/Night" << setw(15) << "Status" << "\n";
        cout << "------------------------------------------------------------\n";
        for (const auto &room : rooms)
        {
            room.displayRoom();
        }
        cout << "------------------------------------------------------------\n";
    }

    void bookRoom() {
        int num;
        cout << "Enter Room Number To Book: ";
        cin >> num;
        for (auto &room : rooms)
        {
            if (room.getRoomNumber() == num)
            {
                if (!room.getReservationStatus())
                {
                    room.setReservationStatus(true);
                    cout << "Success! Room " << num << " has been booked.\n";
                }
                else
                {
                    cout << "[Error] Room is already reserved!\n";
                }
                return;
            }
        }
        cout << "[Error] Room number not found.\n";
    }

    void checkOutRoom()
    {
        int num;
        cout << "Enter Room Number for checkout: ";
        cin >> num;

        for (auto &room : rooms)
        {
            if (room.getRoomNumber() == num)
            {
                if (room.getReservationStatus())
                {
                    room.setReservationStatus(false);
                    cout << "Success! Checkout complete for Room " << num << ".\n";
                }
                else
                {
                    cout << "[Notice] Room is already empty and available.\n";
                }
                return;
            }
        }
        cout << "[Error] Room number not found.\n";
    }
};

int main() {
    Hotel myHotel;
    int choice;

    while (true) {
        cout << "\n=== Hotel Management System ===\n"
             << "1. View All Rooms\n"
             << "2. Book a Room\n"
             << "3. Check-Out / Vacate Room\n"
             << "4. Exit\n"
             << "Enter your choice: ";
        cin >> choice;
        if (choice == 4)
            break;

        switch (choice)
        {
        case 1:
            myHotel.displayAllRooms();
            break;
        case 2:
            myHotel.bookRoom();
            break;
        case 3:
            myHotel.checkOutRoom();
            break;
        default:
            cout << "[Error] Invalid selection!\n";
        }
    }
    return 0;
}