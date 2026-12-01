#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <limits>
#include <ctime>
#include <cctype>
#include <cstdlib>
using namespace std;

const double VAT_RATE = 0.12;
const int LOW_STOCK_LEVEL = 2;
const int MAX_CARS = 100;
const int MAX_SALES = 500;

// ---------- STRUCTS ----------
struct Car {
    int id;
    string brand;
    string model;
    int year;
    double price;
    int stock;
};

struct Sale {
    int carId;
    string carName;
    string customer;
    string phone;
    string address;
    int qty;
    string date;
    double subtotal;
    double discountPercent;
    double discountAmount;
    double vat;
    double total;
};

// ---------- GLOBAL VARIABLES ----------
Car cars[MAX_CARS];
Sale sales[MAX_SALES];
int carCount = 0;
int saleCount = 0;
int nextCarId = 1001;

// ---------- HELPER FUNCTIONS ----------

// Gets today's date as YYYY-MM-DD
string getToday() {
    time_t t = time(NULL);
    tm *now = localtime(&t);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", now);
    return string(buffer);
}

// Converts a string to lowercase (used in search)
string toLower(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

void pauseScreen() {
    cout << "\nPress ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Stops the program if the input is closed (Ctrl+D / Ctrl+Z)
void checkInput() {
    if (cin.eof()) {
        cout << "\nInput closed. Exiting program.\n";
        exit(0);
    }
}

int readInt(string prompt, int minValue, int maxValue) {
    int x;
    while (true) {
        cout << prompt;
        cin >> x;
        checkInput();
        if (cin.fail() || x < minValue || x > maxValue) {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
    }
}

double readDouble(string prompt, double minValue, double maxValue) {
    double x;
    while (true) {
        cout << prompt;
        cin >> x;
        checkInput();
        if (cin.fail() || x < minValue || x > maxValue) {
            cout << "Invalid amount. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
    }
}

string readText(string prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        checkInput();
        if (s.empty()) {
            cout << "Input cannot be empty.\n";
        } else if (s.find('|') != string::npos) {
            cout << "The | character is not allowed.\n";
        } else {
            return s;
        }
    }
}

// ---------- FILE HANDLING ----------

void saveData() {
    ofstream carFile("cars.txt");
    for (int i = 0; i < carCount; i++) {
        carFile << cars[i].id << "|" << cars[i].brand << "|" << cars[i].model << "|"
                << cars[i].year << "|" << fixed << setprecision(2) << cars[i].price << "|"
                << cars[i].stock << "\n";
    }
    carFile.close();

    ofstream saleFile("sales.txt");
    for (int i = 0; i < saleCount; i++) {
        saleFile << sales[i].carId << "|" << sales[i].carName << "|" << sales[i].customer << "|"
                 << sales[i].phone << "|" << sales[i].address << "|" << sales[i].qty << "|"
                 << sales[i].date << "|" << fixed << setprecision(2) << sales[i].subtotal << "|"
                 << sales[i].discountPercent << "|" << sales[i].discountAmount << "|"
                 << sales[i].vat << "|" << sales[i].total << "\n";
    }
    saleFile.close();
}

// Loads saved data. Returns false if cars.txt does not exist yet (first run).
bool loadData() {
    string line;
    string part;

    ifstream carFile("cars.txt");
    if (!carFile) {
        return false;
    }
    while (getline(carFile, line) && carCount < MAX_CARS) {
        stringstream ss(line);
        Car c;
        getline(ss, part, '|');
        c.id = atoi(part.c_str());
        getline(ss, c.brand, '|');
        getline(ss, c.model, '|');
        getline(ss, part, '|');
        c.year = atoi(part.c_str());
        getline(ss, part, '|');
        c.price = atof(part.c_str());
        getline(ss, part, '|');
        c.stock = atoi(part.c_str());

        cars[carCount] = c;
        carCount++;
        if (c.id >= nextCarId) {
            nextCarId = c.id + 1;
        }
    }
    carFile.close();

    ifstream saleFile("sales.txt");
    while (getline(saleFile, line) && saleCount < MAX_SALES) {
        stringstream ss(line);
        Sale s;
        getline(ss, part, '|');
        s.carId = atoi(part.c_str());
        getline(ss, s.carName, '|');
        getline(ss, s.customer, '|');
        getline(ss, s.phone, '|');
        getline(ss, s.address, '|');
        getline(ss, part, '|');
        s.qty = atoi(part.c_str());
        getline(ss, s.date, '|');
        getline(ss, part, '|');
        s.subtotal = atof(part.c_str());
        getline(ss, part, '|');
        s.discountPercent = atof(part.c_str());
        getline(ss, part, '|');
        s.discountAmount = atof(part.c_str());
        getline(ss, part, '|');
        s.vat = atof(part.c_str());
        getline(ss, part, '|');
        s.total = atof(part.c_str());

        sales[saleCount] = s;
        saleCount++;
    }
    saleFile.close();
    return true;
}

// ---------- INVENTORY ----------

// Returns the position of the car in the array, or -1 if not found
int findCar(int id) {
    for (int i = 0; i < carCount; i++) {
        if (cars[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printCarHeader() {
    cout << left << setw(8) << "ID" << setw(16) << "BRAND" << setw(20) << "MODEL"
         << setw(8) << "YEAR" << setw(18) << "PRICE" << "STOCK" << endl;
    cout << string(85, '-') << endl;
}

void printCar(Car c) {
    cout << left << setw(8) << c.id << setw(16) << c.brand << setw(20) << c.model
         << setw(8) << c.year << "PHP " << setw(14) << fixed << setprecision(2) << c.price
         << c.stock << endl;
}

void listCars() {
    cout << "\n==================== CAR INVENTORY ====================\n";
    if (carCount == 0) {
        cout << "No cars in inventory.\n";
        return;
    }
    printCarHeader();
    for (int i = 0; i < carCount; i++) {
        printCar(cars[i]);
    }
}

void addCar() {
    if (carCount >= MAX_CARS) {
        cout << "Inventory is full.\n";
        return;
    }
    cout << "\n--- ADD CAR ---\n";
    Car c;
    c.id = nextCarId;
    nextCarId++;
    c.brand = readText("Brand: ");
    c.model = readText("Model: ");
    c.year = readInt("Year (1990-2035): ", 1990, 2035);
    c.price = readDouble("Price (PHP): ", 1, 1000000000);
    c.stock = readInt("Stock: ", 0, 100000);

    cars[carCount] = c;
    carCount++;
    saveData();
    cout << "Car added. Assigned ID: " << c.id << endl;
}

void editCar() {
    int id = readInt("Enter car ID to edit: ", 1, 10000000);
    int i = findCar(id);
    if (i == -1) {
        cout << "Car not found.\n";
        return;
    }
    printCarHeader();
    printCar(cars[i]);

    cout << "Enter updated details:\n";
    cars[i].brand = readText("Brand: ");
    cars[i].model = readText("Model: ");
    cars[i].year = readInt("Year (1990-2035): ", 1990, 2035);
    cars[i].price = readDouble("Price (PHP): ", 1, 1000000000);
    cars[i].stock = readInt("Stock: ", 0, 100000);
    saveData();
    cout << "Car updated.\n";
}

void deleteCar() {
    int id = readInt("Enter car ID to delete: ", 1, 10000000);
    int i = findCar(id);
    if (i == -1) {
        cout << "Car not found.\n";
        return;
    }
    cout << "Delete " << cars[i].brand << " " << cars[i].model << "?\n";
    int yes = readInt("1 = Yes, 0 = No: ", 0, 1);
    if (yes == 1) {
        // move the cars after it one step to the left
        for (int j = i; j < carCount - 1; j++) {
            cars[j] = cars[j + 1];
        }
        carCount--;
        saveData();
        cout << "Car deleted.\n";
    } else {
        cout << "Cancelled.\n";
    }
}

void searchCars() {
    string key = readText("Search by ID, brand, or model: ");
    key = toLower(key);

    // first, count how many matches
    int matches = 0;
    for (int i = 0; i < carCount; i++) {
        string text = to_string(cars[i].id) + " " + cars[i].brand + " " + cars[i].model;
        text = toLower(text);
        if (text.find(key) != string::npos) {
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No matching cars found.\n";
        return;
    }

    // then print them
    printCarHeader();
    for (int i = 0; i < carCount; i++) {
        string text = to_string(cars[i].id) + " " + cars[i].brand + " " + cars[i].model;
        text = toLower(text);
        if (text.find(key) != string::npos) {
            printCar(cars[i]);
        }
    }
}

// Bubble sort
void sortCars() {
    cout << "1. Price low to high\n";
    cout << "2. Price high to low\n";
    cout << "3. Newest year\n";
    cout << "4. Brand A-Z\n";
    cout << "5. Stock low to high\n";
    int choice = readInt("Sort by: ", 1, 5);

    for (int i = 0; i < carCount - 1; i++) {
        for (int j = 0; j < carCount - i - 1; j++) {
            bool swapNeeded = false;
            if (choice == 1 && cars[j].price > cars[j + 1].price) swapNeeded = true;
            if (choice == 2 && cars[j].price < cars[j + 1].price) swapNeeded = true;
            if (choice == 3 && cars[j].year < cars[j + 1].year) swapNeeded = true;
            if (choice == 4 && cars[j].brand > cars[j + 1].brand) swapNeeded = true;
            if (choice == 5 && cars[j].stock > cars[j + 1].stock) swapNeeded = true;

            if (swapNeeded) {
                Car temp = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = temp;
            }
        }
    }
    saveData();
    listCars();
}

void inventoryMenu() {
    while (true) {
        cout << "\n========== INVENTORY MANAGEMENT ==========\n";
        cout << "1. View all cars\n";
        cout << "2. Add car\n";
        cout << "3. Edit car\n";
        cout << "4. Delete car\n";
        cout << "5. Search car\n";
        cout << "6. Sort inventory\n";
        cout << "0. Back\n";
        int choice = readInt("Select: ", 0, 6);

        if (choice == 0) {
            return;
        } else if (choice == 1) {
            listCars();
        } else if (choice == 2) {
            addCar();
        } else if (choice == 3) {
            editCar();
        } else if (choice == 4) {
            deleteCar();
        } else if (choice == 5) {
            searchCars();
        } else if (choice == 6) {
            sortCars();
        }
        pauseScreen();
    }
}

// ---------- SALES ----------

void printReceipt(Sale s) {
    cout << fixed << setprecision(2);
    cout << "\n==================================================\n";
    cout << "                 NEXUS AUTO DEALERSHIP\n";
    cout << "                     SALES RECEIPT\n";
    cout << "==================================================\n";
    cout << "Date: " << s.date << endl;
    cout << "Customer: " << s.customer << endl;
    cout << "Phone: " << s.phone << endl;
    cout << "Address: " << s.address << endl;
    cout << "--------------------------------------------------\n";
    cout << "Car: " << s.carName << " (ID " << s.carId << ")\n";
    cout << "Quantity: " << s.qty << endl;
    cout << "Subtotal: PHP " << s.subtotal << endl;
    cout << "Discount (" << s.discountPercent << "%): -PHP " << s.discountAmount << endl;
    cout << "VAT (12%): PHP " << s.vat << endl;
    cout << "--------------------------------------------------\n";
    cout << "TOTAL: PHP " << s.total << endl;
    cout << "==================================================\n";
    cout << "             Thank you for your purchase!\n";
    cout << "==================================================\n";
}

void newSale() {
    if (saleCount >= MAX_SALES) {
        cout << "Sales record limit reached.\n";
        return;
    }
    if (carCount == 0) {
        cout << "\nNo cars to sell yet. Add a car first in Inventory Management.\n";
        return;
    }
    listCars();

    int id = readInt("Enter car ID to sell: ", 1, 10000000);
    int i = findCar(id);
    if (i == -1) {
        cout << "Car not found.\n";
        return;
    }
    if (cars[i].stock <= 0) {
        cout << "This car is out of stock.\n";
        return;
    }

    Sale s;
    s.carId = id;
    s.carName = cars[i].brand + " " + cars[i].model;
    s.qty = readInt("Quantity: ", 1, cars[i].stock);
    s.customer = readText("Customer name: ");
    s.phone = readText("Phone: ");
    s.address = readText("Address: ");
    s.date = getToday();
    s.discountPercent = readDouble("Discount percentage (0-100): ", 0, 100);

    // computations
    s.subtotal = cars[i].price * s.qty;
    s.discountAmount = s.subtotal * s.discountPercent / 100;
    s.vat = (s.subtotal - s.discountAmount) * VAT_RATE;
    s.total = s.subtotal - s.discountAmount + s.vat;

    cars[i].stock = cars[i].stock - s.qty;
    sales[saleCount] = s;
    saleCount++;
    saveData();
    printReceipt(s);
}

void salesHistory() {
    cout << "\n==================== SALES HISTORY ====================\n";
    if (saleCount == 0) {
        cout << "No sales recorded.\n";
        return;
    }
    cout << fixed << setprecision(2);
    for (int i = 0; i < saleCount; i++) {
        cout << i + 1 << ". " << sales[i].date << " | " << sales[i].customer << " | "
             << sales[i].carName << " | Qty: " << sales[i].qty << " | PHP "
             << sales[i].total << endl;
    }
}

// ---------- REPORTS ----------

void reports() {
    double inventoryValue = 0;
    double revenue = 0;
    int totalStock = 0;
    int lowStock = 0;
    int unitsSold = 0;

    for (int i = 0; i < carCount; i++) {
        inventoryValue += cars[i].price * cars[i].stock;
        totalStock += cars[i].stock;
        if (cars[i].stock <= LOW_STOCK_LEVEL) {
            lowStock++;
        }
    }
    for (int i = 0; i < saleCount; i++) {
        revenue += sales[i].total;
        unitsSold += sales[i].qty;
    }

    cout << fixed << setprecision(2);
    cout << "\n==================== SYSTEM REPORTS ====================\n";
    cout << "Cars listed: " << carCount << endl;
    cout << "Total units in stock: " << totalStock << endl;
    cout << "Low/out-of-stock models: " << lowStock << endl;
    cout << "Inventory value: PHP " << inventoryValue << endl;
    cout << "Total transactions: " << saleCount << endl;
    cout << "Units sold: " << unitsSold << endl;
    cout << "Total sales revenue: PHP " << revenue << endl;
}

// ---------- RESET ----------

// Deletes ALL cars and sales (cannot be undone)
void resetData() {
    cout << "\nWARNING: This will delete ALL cars and ALL sales records.\n";
    int yes = readInt("1 = Yes, delete everything, 0 = No: ", 0, 1);
    if (yes == 1) {
        carCount = 0;
        saleCount = 0;
        nextCarId = 1001;
        saveData();
        cout << "All data has been reset.\n";
    } else {
        cout << "Cancelled.\n";
    }
}

// ---------- MAIN ----------

int main() {
    loadData();

    // One-time cleanup of the old sample inventory.
    // After this first launch, cars added by the user will be saved normally.
    ifstream setupCheck("inventory_setup_done.txt");
    if (!setupCheck) {
        carCount = 0;
        nextCarId = 1001;
        saveData();  // clears the old cars.txt inventory
        ofstream setupDone("inventory_setup_done.txt");
        setupDone << "Inventory initialized.\n";
        setupDone.close();
        cout << "Starting with an empty inventory. Add your own cars to begin.\n";
    }
    setupCheck.close();

    while (true) {
        cout << "\n\n====================================================\n";
        cout << "             NEXUS AUTO DEALERSHIP SYSTEM\n";
        cout << "====================================================\n";
        cout << "1. Inventory Management\n";
        cout << "2. Sell Car (with receipt)\n";
        cout << "3. Sales History\n";
        cout << "4. Reports / Dashboard Summary\n";
        cout << "5. Save Data\n";
        cout << "6. Reset All Data\n";
        cout << "0. Exit\n";
        cout << "====================================================\n";
        int choice = readInt("Enter your choice: ", 0, 6);

        if (choice == 1) {
            inventoryMenu();
        } else if (choice == 2) {
            newSale();
            pauseScreen();
        } else if (choice == 3) {
            salesHistory();
            pauseScreen();
        } else if (choice == 4) {
            reports();
            pauseScreen();
        } else if (choice == 5) {
            saveData();
            cout << "Data saved successfully.\n";
            pauseScreen();
        } else if (choice == 6) {
            resetData();
            pauseScreen();
        } else if (choice == 0) {
            saveData();
            cout << "Data saved. Thank you for using NEXUS Auto Dealership System!\n";
            return 0;
        }
    }
}
