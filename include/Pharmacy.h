#ifndef PHARMACY_H
#define PHARMACY_H

#include <vector>
#include <string>
#include "Medicine.h"

/**
 * @class Pharmacy
 * @brief Manages the medicine inventory, billing, and persistent storage.
 *
 * This class owns the collection of Medicine objects and provides all
 * operations needed to add, search, update, delete, bill, and persist
 * medicine records to/from a file.
 */
class Pharmacy {
private:
    std::vector<Medicine> medicines;
    std::string dataFilePath;

    // Threshold below which stock is considered "low"
    static const int LOW_STOCK_THRESHOLD = 10;

    // Internal helper: finds index of medicine by ID, returns -1 if not found
    int findMedicineIndexById(int id) const;

public:
    // ---------- Constructor ----------
    explicit Pharmacy(const std::string& filePath);

    // ---------- Medicine Module ----------
    bool addMedicine(const Medicine& medicine);
    void displayAllMedicines() const;
    bool searchMedicineById(int id) const;
    bool searchMedicineByName(const std::string& name) const;
    bool updateMedicine(int id, double newPrice, int newQuantity,
                          const std::string& newExpiryDate, const std::string& newCategory);
    bool deleteMedicine(int id);

    // ---------- Inventory Module ----------
    void checkStock(int id) const;
    void showLowStockAlerts() const;
    void showExpiryAlerts(const std::string& currentDate) const;

    // ---------- Billing Module ----------
    bool generateBill(int id, int billQuantity);

    // ---------- Storage Module ----------
    void loadFromFile();
    void saveToFile() const;

    // ---------- Utility ----------
    bool isDuplicateId(int id) const;
    int getNextAvailableId() const;
    size_t getTotalMedicineCount() const;
};

#endif // PHARMACY_H