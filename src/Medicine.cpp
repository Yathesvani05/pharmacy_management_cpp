#include "../include/Medicine.h"
#include <iostream>
#include <sstream>
#include <iomanip>

// ---------- Constructors ----------

// Default constructor: initializes a blank medicine record
Medicine::Medicine()
    : id(0), name(""), price(0.0), quantity(0), expiryDate(""), category("") {}

// Parameterized constructor with validation applied through setters
Medicine::Medicine(int id, const std::string& name, double price, int quantity,
                    const std::string& expiryDate, const std::string& category) {
    this->id = id;
    setName(name);
    setPrice(price);
    setQuantity(quantity);
    setExpiryDate(expiryDate);
    setCategory(category);
}

// ---------- Getters ----------

int Medicine::getId() const { return id; }
std::string Medicine::getName() const { return name; }
double Medicine::getPrice() const { return price; }
int Medicine::getQuantity() const { return quantity; }
std::string Medicine::getExpiryDate() const { return expiryDate; }
std::string Medicine::getCategory() const { return category; }

// ---------- Setters (with validation) ----------

void Medicine::setId(int newId) {
    if (newId < 0) {
        std::cerr << "Warning: Medicine ID cannot be negative. Setting to 0.\n";
        id = 0;
    } else {
        id = newId;
    }
}

void Medicine::setName(const std::string& newName) {
    if (newName.empty()) {
        name = "Unnamed Medicine";
    } else {
        name = newName;
    }
}

void Medicine::setPrice(double newPrice) {
    if (newPrice < 0.0) {
        std::cerr << "Warning: Price cannot be negative. Setting to 0.\n";
        price = 0.0;
    } else {
        price = newPrice;
    }
}

void Medicine::setQuantity(int newQuantity) {
    if (newQuantity < 0) {
        std::cerr << "Warning: Quantity cannot be negative. Setting to 0.\n";
        quantity = 0;
    } else {
        quantity = newQuantity;
    }
}

void Medicine::setExpiryDate(const std::string& newExpiryDate) {
    if (newExpiryDate.empty()) {
        expiryDate = "N/A";
    } else {
        expiryDate = newExpiryDate;
    }
}

void Medicine::setCategory(const std::string& newCategory) {
    if (newCategory.empty()) {
        category = "General";
    } else {
        category = newCategory;
    }
}

// ---------- Utility Methods ----------

// Reduces stock quantity after a billing transaction
void Medicine::reduceStock(int amount) {
    if (amount < 0) {
        std::cerr << "Warning: Cannot reduce stock by a negative amount.\n";
        return;
    }
    if (amount > quantity) {
        std::cerr << "Warning: Reduction amount exceeds available stock.\n";
        return;
    }
    quantity -= amount;
}

// Prints a single medicine's details in a formatted row
void Medicine::display() const {
    std::cout << std::left
               << std::setw(6)  << id
               << std::setw(22) << name
               << std::setw(10) << category
               << std::setw(10) << price
               << std::setw(10) << quantity
               << std::setw(12) << expiryDate
               << "\n";
}

// ---------- File I/O Helpers ----------

// Converts medicine record into a pipe-delimited string for file storage.
// Pipe delimiter is used because medicine names may contain spaces or commas.
std::string Medicine::toFileString() const {
    std::ostringstream oss;
    oss << id << "|" << name << "|" << price << "|" << quantity << "|"
        << expiryDate << "|" << category;
    return oss.str();
}

// Parses a pipe-delimited line from file into a Medicine object
Medicine Medicine::fromFileString(const std::string& line) {
    std::stringstream ss(line);
    std::string token;

    int fileId = 0;
    std::string fileName, fileExpiry, fileCategory;
    double filePrice = 0.0;
    int fileQuantity = 0;

    // Parse ID
    if (std::getline(ss, token, '|')) fileId = std::stoi(token);
    // Parse Name
    std::getline(ss, fileName, '|');
    // Parse Price
    if (std::getline(ss, token, '|')) filePrice = std::stod(token);
    // Parse Quantity
    if (std::getline(ss, token, '|')) fileQuantity = std::stoi(token);
    // Parse Expiry Date
    std::getline(ss, fileExpiry, '|');
    // Parse Category
    std::getline(ss, fileCategory, '|');

    return Medicine(fileId, fileName, filePrice, fileQuantity, fileExpiry, fileCategory);
}