#include <iostream>
#include <limits>
#include <string>
#include "../include/Admin.h"
#include "../include/Pharmacy.h"

// ---------- Input Validation Helpers ----------

// Reads an integer safely, re-prompting on invalid input
int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a whole number.\n";
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

// Reads a double safely, re-prompting on invalid input
double readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a valid number.\n";
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

// Reads a full line of text (supports spaces), re-prompting if empty
std::string readLine(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (value.empty()) {
            std::cout << "Input cannot be empty. Please try again.\n";
        } else {
            return value;
        }
    }
}

// ---------- Menu Display ----------

void printMainMenu() {
    std::cout << "\n==================================\n";
    std::cout << "     PHARMACY MANAGEMENT SYSTEM\n";
    std::cout << "==================================\n";
    std::cout << "1. Add Medicine\n";
    std::cout << "2. Display All Medicines\n";
    std::cout << "3. Search Medicine\n";
    std::cout << "4. Update Medicine\n";
    std::cout << "5. Delete Medicine\n";
    std::cout << "6. Check Stock\n";
    std::cout << "7. Low Stock Alerts\n";
    std::cout << "8. Expiry Alerts\n";
    std::cout << "9. Generate Bill\n";
    std::cout << "0. Exit\n";
    std::cout << "----------------------------------\n";
}

// ---------- Menu Handlers ----------

void handleAddMedicine(Pharmacy& pharmacy) {
    std::cout << "\n--- Add Medicine ---\n";
    int id = readInt("Enter Medicine ID: ");

    if (pharmacy.isDuplicateId(id)) {
        std::cout << "Error: Medicine ID " << id << " already exists. Use a unique ID.\n";
        return;
    }

    std::string name = readLine("Enter Medicine Name: ");
    std::string category = readLine("Enter Category (e.g., Tablet, Syrup): ");
    double price = readDouble("Enter Price: ");
    int quantity = readInt("Enter Quantity: ");
    std::string expiry = readLine("Enter Expiry Date (DD-MM-YYYY): ");

    Medicine newMedicine(id, name, price, quantity, expiry, category);
    pharmacy.addMedicine(newMedicine);
}

void handleSearchMedicine(Pharmacy& pharmacy) {
    std::cout << "\n--- Search Medicine ---\n";
    std::cout << "1. Search by ID\n";
    std::cout << "2. Search by Name\n";
    int choice = readInt("Enter choice: ");

    if (choice == 1) {
        int id = readInt("Enter Medicine ID: ");
        pharmacy.searchMedicineById(id);
    } else if (choice == 2) {
        std::string name = readLine("Enter Medicine Name (or part of it): ");
        pharmacy.searchMedicineByName(name);
    } else {
        std::cout << "Invalid choice.\n";
    }
}

void handleUpdateMedicine(Pharmacy& pharmacy) {
    std::cout << "\n--- Update Medicine ---\n";
    int id = readInt("Enter Medicine ID to update: ");

    if (!pharmacy.searchMedicineById(id)) {
        return; // Not found, message already printed
    }

    double price = readDouble("Enter New Price: ");
    int quantity = readInt("Enter New Quantity: ");
    std::string expiry = readLine("Enter New Expiry Date (DD-MM-YYYY): ");
    std::string category = readLine("Enter New Category: ");

    pharmacy.updateMedicine(id, price, quantity, expiry, category);
}

void handleDeleteMedicine(Pharmacy& pharmacy) {
    std::cout << "\n--- Delete Medicine ---\n";
    int id = readInt("Enter Medicine ID to delete: ");
    pharmacy.deleteMedicine(id);
}

void handleCheckStock(Pharmacy& pharmacy) {
    std::cout << "\n--- Check Stock ---\n";
    int id = readInt("Enter Medicine ID: ");
    pharmacy.checkStock(id);
}

void handleExpiryAlerts(Pharmacy& pharmacy) {
    std::cout << "\n--- Expiry Alerts ---\n";
    std::string currentDate = readLine("Enter today's date (DD-MM-YYYY): ");
    pharmacy.showExpiryAlerts(currentDate);
}

void handleGenerateBill(Pharmacy& pharmacy) {
    std::cout << "\n--- Generate Bill ---\n";
    int id = readInt("Enter Medicine ID: ");
    int qty = readInt("Enter Quantity: ");
    pharmacy.generateBill(id, qty);
}

// ---------- Main Application Loop ----------

int main() {
    // Admin authentication before granting access to the system
    Admin admin; // Uses default credentials: admin / 1234
    if (!admin.login()) {
        std::cout << "Access denied. Exiting application.\n";
        return 1;
    }

    // Pharmacy automatically loads existing data from file on construction
    Pharmacy pharmacy("data/medicines.txt");

    bool running = true;
    while (running) {
        printMainMenu();
        int choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: handleAddMedicine(pharmacy); break;
            case 2: pharmacy.displayAllMedicines(); break;
            case 3: handleSearchMedicine(pharmacy); break;
            case 4: handleUpdateMedicine(pharmacy); break;
            case 5: handleDeleteMedicine(pharmacy); break;
            case 6: handleCheckStock(pharmacy); break;
            case 7: pharmacy.showLowStockAlerts(); break;
            case 8: handleExpiryAlerts(pharmacy); break;
            case 9: handleGenerateBill(pharmacy); break;
            case 0:
                std::cout << "\nExiting Pharmacy Management System. Goodbye!\n";
                running = false;
                break;
            default:
                std::cout << "Invalid choice. Please select a valid menu option.\n";
        }
    }

    return 0;
}