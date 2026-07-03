#ifndef MEDICINE_H
#define MEDICINE_H

#include <string>

/**
 * @class Medicine
 * @brief Represents a single medicine record in the pharmacy inventory.
 *
 * Encapsulates all data related to a medicine (ID, name, price, quantity,
 * expiry date, category) and provides controlled access via getters/setters.
 */
class Medicine {
private:
    int id;
    std::string name;
    double price;
    int quantity;
    std::string expiryDate;   // Format: DD-MM-YYYY
    std::string category;     // e.g., Tablet, Syrup, Injection

public:
    // ---------- Constructors ----------
    Medicine();
    Medicine(int id, const std::string& name, double price, int quantity,
              const std::string& expiryDate, const std::string& category);

    // ---------- Getters ----------
    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getQuantity() const;
    std::string getExpiryDate() const;
    std::string getCategory() const;

    // ---------- Setters (with validation) ----------
    void setId(int newId);
    void setName(const std::string& newName);
    void setPrice(double newPrice);
    void setQuantity(int newQuantity);
    void setExpiryDate(const std::string& newExpiryDate);
    void setCategory(const std::string& newCategory);

    // ---------- Utility Methods ----------
    void reduceStock(int amount);   // Reduces quantity after billing
    void display() const;           // Prints medicine details to console

    // ---------- File I/O Helpers ----------
    std::string toFileString() const;                       // Serialize for file storage
    static Medicine fromFileString(const std::string& line); // Deserialize from file line
};

#endif // MEDICINE_H