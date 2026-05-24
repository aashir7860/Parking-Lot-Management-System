#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable : 4996)

#include <iostream>
#include <conio.h>    // for _getch() on Windows
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <memory>

using namespace std;

// -------------------- Data Model --------------------
struct Car {
    int vno = 0;
    double hours = 0.0;
    string driver;
    string timeslot;
    bool vip = false;

    // Serialize to single-line text: vno;driver;hours;timeslot;vip
    string serialize() const {
        ostringstream oss;
        oss << vno << ';'
            << driver << ';'
            << hours << ';'
            << timeslot << ';'
            << (vip ? '1' : '0');
        return oss.str();
    }

    static Car deserialize(const string& line) {
        Car c;
        istringstream iss(line);
        string token;

        if (!getline(iss, token, ';')) return c;
        c.vno = stoi(token);

        if (!getline(iss, token, ';')) return c;
        c.driver = token;

        if (!getline(iss, token, ';')) return c;
        c.hours = stod(token);

        if (!getline(iss, token, ';')) return c;
        c.timeslot = token;

        if (!getline(iss, token, ';')) return c;
        c.vip = (token == "1");
        return c;
    }

    void printShort() const {
        cout << "Car No: " << vno << " | Driver: " << driver << " | Hours: " << hours
            << " | Slot: " << timeslot << " | VIP: " << (vip ? "Yes" : "No") << '\n';
    }

    void printFull() const {
        cout << "\n\tDriver Name: " << driver
            << "\n\tCar No: " << vno
            << "\n\tHours of Stay: " << hours
            << "\n\tTime Slot: " << timeslot
            << "\n\tVIP: " << (vip ? "Yes" : "No") << "\n";
    }
};

// -------------------- Linked List Node --------------------
struct Node {
    Car car;
    Node* prev = nullptr;
    Node* next = nullptr;
    Node(const Car& c) : car(c) {}
};

// -------------------- Global in-memory structures (DSA focus) --------------------
Node* head = nullptr;
Node* tail = nullptr;
// hash index: car number -> node pointer
unordered_map<int, Node*> indexMap;

const string DATA_FILE = "parking3.txt";

// -------------------- Linked list helpers --------------------
void pushBack(const Car& c) {
    Node* node = new Node(c);
    if (!head) {
        head = tail = node;
    }
    else {
        tail->next = node;
        node->prev = tail;
        tail = node;
    }
    indexMap[c.vno] = node;
}

bool removeNode(Node* node) {
    if (!node) return false;
    if (node->prev) node->prev->next = node->next;
    else head = node->next;

    if (node->next) node->next->prev = node->prev;
    else tail = node->prev;

    indexMap.erase(node->car.vno);
    delete node;
    return true;
}

void clearList() {
    Node* cur = head;
    while (cur) {
        Node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head = tail = nullptr;
    indexMap.clear();
}

// -------------------- File I/O helpers --------------------
void loadFromFile() {
    clearList();
    ifstream fin(DATA_FILE);
    if (!fin.is_open()) return;
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        Car c = Car::deserialize(line);
        pushBack(c);
    }
    fin.close();
}

bool saveToFile() {
    ofstream fout(DATA_FILE, ios::trunc);
    if (!fout.is_open()) return false;
    Node* cur = head;
    while (cur) {
        fout << cur->car.serialize() << '\n';
        cur = cur->next;
    }
    fout.close();
    return true;
}

// -------------------- Application logic using DSA structures --------------------
void arrival() {
    Car c;
    cout << "\nEnter driver name: ";
    cin >> ws;
    getline(cin, c.driver);

    cout << "Enter car number (int): ";
    while (!(cin >> c.vno)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid. Enter numeric car number: ";
    }

    // prevent duplicate car numbers
    if (indexMap.find(c.vno) != indexMap.end()) {
        cout << "Car number already parked. Arrival cancelled.\n";
        return;
    }

    cout << "Enter hours of stay (e.g. 3.5): ";
    while (!(cin >> c.hours)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid. Enter numeric hours: ";
    }

    cout << "Enter time slot (text): ";
    cin >> ws;
    getline(cin, c.timeslot);

    cout << "Is VIP? (y/n): ";
    char ch; cin >> ch;
    c.vip = (ch == 'y' || ch == 'Y');

    // push to linked list (queue behavior)
    pushBack(c);

    // append to file (fast), but we can also save full file to keep simple
    // For reliability, save full list:
    if (!saveToFile()) {
        cout << "Warning: failed to save to disk.\n";
    }

    cout << "Arrival recorded and added to in-memory list.\n";
}

void viewAllRecords() {
    if (!head) {
        cout << "\nNo records found.\n";
        return;
    }
    cout << "\n--- All parked cars (in arrival order) ---\n";
    Node* cur = head;
    int pos = 1;
    while (cur) {
        cout << pos++ << ". ";
        cur->car.printShort();
        cur = cur->next;
    }
    cout << "-----------------------------------------\n";
}

void totalChargesWithDetails() {
    if (!head) {
        cout << "\nNo records found.\n";
        return;
    }
    cout << "\n--- Parking charges ---\n";
    Node* cur = head;
    while (cur) {
        double rate = cur->car.vip ? 20.0 : 25.0;
        double amount = cur->car.hours * rate;
        cout << "\nCar No: " << cur->car.vno << " | Driver: " << cur->car.driver
            << " | Hours: " << cur->car.hours << " | Rate: " << rate
            << " | Amount: " << amount << '\n';
        cur = cur->next;
    }
    cout << "-----------------------------------------\n";
}

void departByCarNumber() {
    cout << "\nEnter car number to depart: ";
    int n;
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid. Enter numeric car number: ";
    }
    auto it = indexMap.find(n);
    if (it == indexMap.end()) {
        cout << "Record not found.\n";
        return;
    }
    Node* node = it->second;
    double rate = node->car.vip ? 20.0 : 25.0;
    double amount = node->car.hours * rate;
    cout << "\nDeparting Car:\n";
    node->car.printFull();
    cout << "Total fee: " << amount << '\n';

    removeNode(node);
    if (!saveToFile()) {
        cout << "Warning: failed to save changes to disk.\n";
    }
    else {
        cout << "Departure recorded and file updated.\n";
    }
}

// -------------------- Simple login (unchanged basic behavior) --------------------
int login() {
    string pass = "";
    char ch;
    cout << "\n\n\n\n\n\n\n\t\t\t\t\tCar Parking Reservation System Login\n";
    cout << "\n\n\n\n\n\n\n\t\t\t\t\t\tEnter Password: ";
    ch = _getch();
    while (ch != 13) {
        pass.push_back(ch);
        cout << '*';
        ch = _getch();
    }
    if (pass == "pass") {
        cout << "\n\n\n\n\t\t\t\t\t  Access Granted! Welcome To Our System \n\n";
        system("PAUSE");
    }
    else {
        cout << "\n\n\n\n\t\t\t\t\tAccess Aborted...Please Try Again!!\n";
        system("PAUSE");
        system("CLS");
        login();
    }
    return 0;
}

// -------------------- Main --------------------
int main() {
    login();

    // Load data into in-memory linked list and build index
    loadFromFile();

    int choice = 0;
    while (true) {
        system("CLS");
        cout << "\n\n\t\t ====== CAR PARKING RESERVATION SYSTEM (DSA Step 1) ======\n";
        cout << "\n\t\t 1. Arrival of a Car\n";
        cout << "\t\t 2. View All Parked Cars (in arrival order)\n";
        cout << "\t\t 3. Total parking charges of all cars with details\n";
        cout << "\t\t 4. Departure of the car (by car number)\n";
        cout << "\t\t 5. Exit Program\n";
        cout << "\n\t\t Select Your Choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input.\n";
            system("PAUSE");
            continue;
        }

        switch (choice) {
        case 1:
            arrival();
            system("PAUSE");
            break;
        case 2:
            viewAllRecords();
            system("PAUSE");
            break;
        case 3:
            totalChargesWithDetails();
            system("PAUSE");
            break;
        case 4:
            departByCarNumber();
            system("PAUSE");
            break;
        case 5:
            cout << "Saving and exiting...\n";
            saveToFile();
            clearList();
            return 0;
        default:
            cout << "Invalid choice.\n";
            system("PAUSE");
            break;
        }
    }
    return 0;
}
