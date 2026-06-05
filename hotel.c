#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Customer
{
    int roomNo;
    string name;
    string mobile;
    int days;
    double bill;
};

void addBooking()
{
    Customer c;

    cout << "\nEnter Room Number: ";
    cin >> c.roomNo;

    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, c.name);

    cout << "Enter Mobile Number: ";
    getline(cin, c.mobile);

    cout << "Enter Number of Days: ";
    cin >> c.days;

    c.bill = c.days * 1500;

    ofstream file("hotel.txt", ios::app);

    file << c.roomNo << "|"
         << c.name << "|"
         << c.mobile << "|"
         << c.days << "|"
         << c.bill << endl;

    file.close();

    cout << "\nRoom Booked Successfully!" << endl;
    cout << "Total Bill: Rs. " << c.bill << endl;
}

void displayBookings()
{
    ifstream file("hotel.txt");

    string record;

    cout << "\n===== CUSTOMER RECORDS =====\n";

    while(getline(file, record))
    {
        cout << record << endl;
    }

    file.close();
}

void searchCustomer()
{
    int room;
    bool found = false;

    cout << "\nEnter Room Number to Search: ";
    cin >> room;

    ifstream file("hotel.txt");

    string line;

    while(getline(file, line))
    {
        size_t pos = line.find("|");

        int roomNo = stoi(line.substr(0, pos));

        if(roomNo == room)
        {
            cout << "\nRecord Found:\n";
            cout << line << endl;
            found = true;
            break;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nCustomer Record Not Found." << endl;
    }
}

void deleteBooking()
{
    int room;
    bool found = false;

    cout << "\nEnter Room Number to Delete: ";
    cin >> room;

    ifstream file("hotel.txt");
    ofstream temp("temp.txt");

    string line;

    while(getline(file, line))
    {
        size_t pos = line.find("|");

        int roomNo = stoi(line.substr(0, pos));

        if(roomNo == room)
        {
            found = true;
            continue;
        }

        temp << line << endl;
    }

    file.close();
    temp.close();

    remove("hotel.txt");
    rename("temp.txt", "hotel.txt");

    if(found)
    {
        cout << "\nBooking Deleted Successfully." << endl;
    }
    else
    {
        cout << "\nRoom Not Found." << endl;
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n==============================";
        cout << "\n HOTEL MANAGEMENT SYSTEM";
        cout << "\n==============================";
        cout << "\n1. Book Room";
        cout << "\n2. View All Bookings";
        cout << "\n3. Search Customer";
        cout << "\n4. Delete Booking";
        cout << "\n5. Exit";
        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addBooking();
                break;

            case 2:
                displayBookings();
                break;

            case 3:
                searchCustomer();
                break;

            case 4:
                deleteBooking();
                break;

            case 5:
                cout << "\nThank You!" << endl;
                break;

            default:
                cout << "\nInvalid Choice!" << endl;
        }

    } while(choice != 5);

    return 0;
}