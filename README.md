# 💊 Pharmacy Management System

A modular, industry-style **Pharmacy Management System** built in modern **C++17**, designed with clean object-oriented architecture, encapsulated classes, robust input validation, and persistent file-based storage.

This project simulates a real-world pharmacy's core operations — inventory management, stock alerts, expiry tracking, and billing — through a clean console interface, structured using professional software engineering practices.

---

## 🚀 Features

### 🔐 Admin Module
- Secure login authentication before accessing the system
- Limited login attempts (3 tries) to prevent brute-force guessing
- Default credentials: `admin` / `1234`

### 💊 Medicine Module
- Add new medicines with full input validation
- Display all medicines in a clean, tabular console format
- Search medicines by ID or by name (partial match supported)
- Update existing medicine details (price, quantity, expiry, category)
- Delete medicines from inventory
- Duplicate Medicine ID prevention

### 📦 Inventory Module
- Check current stock for any medicine
- Automatic **Low Stock Alerts** (below threshold)
- Automatic **Expiry Alerts** based on a given date

### 🧾 Billing Module
- Generate professional, formatted customer bills
- Automatic stock deduction after every sale
- Prevents billing more units than are available in stock

### 💾 Storage Module
- Medicine records persist in `data/medicines.txt`
- Data is **automatically loaded** on application startup
- Data is **automatically saved** after every add, update, delete, or billing operation

---

## 🏗️ Tech Stack & Concepts Demonstrated

| Concept | Where It's Used |
|---|---|
| Object-Oriented Programming | `Medicine`, `Pharmacy`, `Admin` classes |
| Encapsulation | Private fields with controlled getters/setters |
| Constructors | Default & parameterized constructors in all classes |
| STL Containers | `std::vector<Medicine>` for dynamic inventory storage |
| File Handling | `<fstream>` for persistent storage in `data/medicines.txt` |
| Modular Programming | Separate `.h` / `.cpp` files per module |
| Input Validation | Safe numeric parsing, empty-string checks, stock/price guards |
| Const Correctness | `const` methods and parameters used throughout |

---

## 📂 Project Structure