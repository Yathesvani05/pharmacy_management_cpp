#include "../include/Pharmacy.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

// ---------- Constructor ----------

// Initializes the pharmacy with the path to its data file and loads existing records
Pharmacy::Pharmacy(const std::string& filePath) : dataFilePath(filePath) {
    loadFromFile();
}

// ---------- Internal Helper ----------

// Returns the vector index of the medicine with the given ID, or -1 if not found
int Pharmacy::findMedicineIndexById(int id) const {
    for (size_t i = 0; i < medicines.size(); ++i) {
        if (medicines[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ---------- Medicine Module ----------

// Adds a new medicine to inventory; rejects duplicate IDs
bool Pharmacy::addMedicine(const Medicine& medicine) {
    if (isDuplicateId(medicine.getId())) {
        std::cout << "Error: Medicine ID " << medicine.getId() << " already exists.\n";
        return false;
    }
    medicines.push_back(medicine);
    saveToFile();
    std::cout << "Medicine added successfully.\n";
    return true;
}

// Displays all medicines in a formatted table
void Pharmacy::displayAllMedicines() const {
    if (medicines.empty()) {
        std::cout << "No medicines available in inventory.\n";
        return;
    }

    std::cout << "\n" << std::left
               << std::setw(6)  << "ID"
               << std::setw(22) << "Name"
               << std::setw(10) << "Category"
               << std::setw(10) << "Price"
               << std::setw(10) << "Qty"
               << std::setw(12) << "Expiry"
               << "\n";
    std::cout << std::string(70, '-') << "\n";

    for (const auto& med : medicines) {
        med.display();
    }
    std::cout << std::string(70, '-') << "\n";
}

// Searches for a medicine by ID and displays it if found
bool Pharmacy::searchMedicineById(int id) const {
    int index = findMedicineIndexById(id);
    if (index == -1) {
        std::cout << "No medicine found with ID " << id << ".\n";
        return false;
    }
    std::cout << "\nMedicine Found:\n";
    std::cout << std::string(70, '-') << "\n";
    medicines[index].display();
    std::cout << std::string(70, '-') << "\n";
    return true;
}

// Searches for medicines by name (case-sensitive substring match)
bool Pharmacy::searchMedicineByName(const std::string& name) const {
    bool found = false;
    std::cout << "\nSearch Results:\n";
    std::cout << std::string(70, '-') << "\n";
    for (const auto& med : medicines) {
        if (med.getName().find(name) != std::string::npos) {
            med.display();
            found = true;
        }
    }
    std::cout << std::string(70, '-') << "\n";
    if (!found) {
        std::cout << "No medicine found matching \"" << name << "\".\n";
    }
    return found;
}

// Updates an existing medicine's mutable fields
bool Pharmacy::updateMedicine(int id, double newPrice, int newQuantity,
                                const std::string& newExpiryDate, const std::string& newCategory) {
    int index = findMedicineIndexById(id);
    if (index == -1) {
        std::cout << "Error: Medicine ID " << id << " not found.\n";
        return false;
    }
    medicines[index].setPrice(newPrice);
    medicines[index].setQuantity(newQuantity);
    medicines[index].setExpiryDate(newExpiryDate);
    medicines[index].setCategory(newCategory);
    saveToFile();
    std::cout << "Medicine updated successfully.\n";
    return true;
}

// Removes a medicine from inventory by ID
bool Pharmacy::deleteMedicine(int id) {
    int index = findMedicineIndexById(id);
    if (index == -1) {
        std::cout << "Error: Medicine ID " << id << " not found.\n";
        return false;
    }
    medicines.erase(medicines.begin() + index);
    saveToFile();
    std::cout << "Medicine deleted successfully.\n";
    return true;
}

// ---------- Inventory Module ----------

// Displays current stock level for a specific medicine
void Pharmacy::checkStock(int id) const {
    int index = findMedicineIndexById(id);
    if (index == -1) {
        std::cout << "Error: Medicine ID " << id << " not found.\n";
        return;
    }
    std::cout << "Stock for \"" << medicines[index].getName() << "\": "
               << medicines[index].getQuantity() << " units.\n";
}

// Lists all medicines whose stock has fallen below the low-stock threshold
void Pharmacy::showLowStockAlerts() const {
    bool anyLow = false;
    std::cout << "\n--- Low Stock Alerts (below " << LOW_STOCK_THRESHOLD << " units) ---\n";
    for (const auto& med : medicines) {
        if (med.getQuantity() < LOW_STOCK_THRESHOLD) {
            std::cout << "- " << med.getName() << " (ID: " << med.getId()
                       << ") | Qty: " << med.getQuantity() << "\n";
            anyLow = true;
        }
    }
    if (!anyLow) {
        std::cout << "No low stock items.\n";
    }
}

// Helper: converts DD-MM-YYYY string into a comparable integer (YYYYMMDD)
static long dateToComparable(const std::string& date) {
    // Expected format: DD-MM-YYYY
    if (date.size() != 10 || date[2] != '-' || date[5] != '-') {
        return -1; // Invalid format, treat as unknown
    }
    try {
        int day = std::stoi(date.substr(0, 2));
        int month = std::stoi(date.substr(3, 2));
        int year = std::stoi(date.substr(6, 4));
        return static_cast<long>(year) * 10000L + month * 100L + day;
    } catch (...) {
        return -1;
    }
}

// Lists all medicines that are expired or expiring based on the given current date
void Pharmacy::showExpiryAlerts(const std::string& currentDate) const {
    long today = dateToComparable(currentDate);
    bool anyExpired = false;

    std::cout << "\n--- Expiry Alerts ---\n";
    for (const auto& med : medicines) {
        long expiry = dateToComparable(med.getExpiryDate());
        if (expiry != -1 && today != -1 && expiry <= today) {
            std::cout << "- " << med.getName() << " (ID: " << med.getId()
                       << ") | Expired On: " << med.getExpiryDate() << "\n";
            anyExpired = true;
        }
    }
    if (!anyExpired) {
        std::cout << "No expired medicines found.\n";
    }
}

// ---------- Billing Module ----------

// Generates a bill for a given medicine and quantity, reducing stock automatically
bool Pharmacy::generateBill(int id, int billQuantity) {
    int index = findMedicineIndexById(id);
    if (index == -1) {
        std::cout << "Error: Medicine ID " << id << " not found.\n";
        return false;
    }
    if (billQuantity <= 0) {
        std::cout << "Error: Bill quantity must be greater than zero.\n";
        return false;
    }
    if (billQuantity > medicines[index].getQuantity()) {
        std::cout << "Error: Insufficient stock. Available: "
                   << medicines[index].getQuantity() << " units.\n";
        return false;
    }

    double total = medicines[index].getPrice() * billQuantity;

    std::cout << "\n==================================\n";
    std::cout << "         PHARMACY BILL\n";
    std::cout << "==================================\n";
    std::cout << "Medicine Name : " << medicines[index].getName() << "\n";
    std::cout << "Price         : " << std::fixed << std::setprecision(2)
               << medicines[index].getPrice() << "\n";
    std::cout << "Quantity      : " << billQuantity << "\n";
    std::cout << "Total         : " << std::fixed << std::setprecision(2) << total << "\n";
    std::cout << "==================================\n";

    medicines[index].reduceStock(billQuantity);
    saveToFile();
    return true;
}

// ---------- Storage Module ----------

// Loads medicine records from the data file into the vector
void Pharmacy::loadFromFile() {
    std::ifstream inFile(dataFilePath);
    if (!inFile.is_open()) {
        std::cout << "Note: No existing data file found. Starting with empty inventory.\n";
        return;
    }

    medicines.clear();
    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        medicines.push_back(Medicine::fromFileString(line));
    }
    inFile.close();
}

// Saves all current medicine records to the data file
void Pharmacy::saveToFile() const {
    std::ofstream outFile(dataFilePath, std::ios::trunc);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open data file for writing.\n";
        return;
    }

    for (const auto& med : medicines) {
        outFile << med.toFileString() << "\n";
    }
    outFile.close();
}

// ---------- Utility ----------

// Checks whether a medicine ID already exists in inventory
bool Pharmacy::isDuplicateId(int id) const {
    return findMedicineIndexById(id) != -1;
}

// Returns a suggested next available ID (highest existing ID + 1)
int Pharmacy::getNextAvailableId() const {
    int maxId = 0;
    for (const auto& med : medicines) {
        maxId = std::max(maxId, med.getId());
    }
    return maxId + 1;
}

// Returns the total number of medicines currently in inventory
size_t Pharmacy::getTotalMedicineCount() const {
    return medicines.size();
}