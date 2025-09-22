#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

// Forward declarations
class Product;

// Interface for discountable items
class Discountable {
public:
    virtual double applyDiscount(double discountRate) = 0;
    virtual ~Discountable() {}
};

// Base Product class
class Product {
protected:
    int id;
    string name;
    double price;
    int stock;
    string description;

public:
    Product(int id, string name, double price, int stock, string description)
        : id(id), name(name), price(price), stock(stock), description(description) {}

    virtual ~Product() {}

    // Getters
    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }
    string getDescription() const { return description; }

    // Setters
    void setPrice(double newPrice) { price = newPrice; }
    void setStock(int newStock) { stock = newStock; }

    // Update stock method
    virtual bool updateStock(int quantity) {
        if (stock + quantity < 0) {
            cout << "Error: Not enough stock for " << name << endl;
            return false;
        }
        stock += quantity;
        return true;
    }

    // Display product information
    virtual void displayInfo() const {
        cout << "ID: " << id << "\nName: " << name << "\nPrice: $" << fixed << setprecision(2) << price
             << "\nStock: " << stock << "\nDescription: " << description << endl;
    }

    // Operator overloading for comparison
    bool operator==(const Product& other) const {
        return id == other.id;
    }

    friend ostream& operator<<(ostream& os, const Product& product);
};

ostream& operator<<(ostream& os, const Product& product) {
    os << "ID: " << product.id << ", Name: " << product.name << ", Price: $" << fixed << setprecision(2) << product.price;
    return os;
}

// Electronics class derived from Product
class Electronics : public Product, public Discountable {
private:
    int warrantyPeriod; // in months
    double powerConsumption; // in watts

public:
    Electronics(int id, string name, double price, int stock, string description, 
                int warranty, double power)
        : Product(id, name, price, stock, description), 
          warrantyPeriod(warranty), powerConsumption(power) {}

    // Getters
    int getWarranty() const { return warrantyPeriod; }
    double getPowerConsumption() const { return powerConsumption; }

    // Override displayInfo
    void displayInfo() const override {
        Product::displayInfo();
        cout << "Warranty: " << warrantyPeriod << " months\nPower Consumption: " 
             << powerConsumption << " watts" << endl;
    }

    // Extend warranty method
    void extendWarranty(int additionalMonths) {
        warrantyPeriod += additionalMonths;
        cout << "Warranty extended by " << additionalMonths << " months. New warranty period: " 
             << warrantyPeriod << " months" << endl;
    }

    // Implement Discountable interface
    double applyDiscount(double discountRate) override {
        if (discountRate < 0 || discountRate > 1) {
            cout << "Invalid discount rate. Must be between 0 and 1." << endl;
            return price;
        }
        double discountedPrice = price * (1 - discountRate);
        cout << "Applying " << (discountRate * 100) << "% discount to " << name 
             << ". New price: $" << fixed << setprecision(2) << discountedPrice << endl;
        return discountedPrice;
    }
};

// Clothing class derived from Product
class Clothing : public Product, public Discountable {
private:
    string size;
    string material;
    string color;

public:
    Clothing(int id, string name, double price, int stock, string description, 
             string size, string material, string color)
        : Product(id, name, price, stock, description), 
          size(size), material(material), color(color) {}

    // Getters
    string getSize() const { return size; }
    string getMaterial() const { return material; }
    string getColor() const { return color; }

    // Override displayInfo
    void displayInfo() const override {
        Product::displayInfo();
        cout << "Size: " << size << "\nMaterial: " << material << "\nColor: " << color << endl;
    }

    // Change size method
    void changeSize(string newSize) {
        size = newSize;
        cout << "Size changed to " << newSize << endl;
    }

    // Implement Discountable interface
    double applyDiscount(double discountRate) override {
        if (discountRate < 0 || discountRate > 1) {
            cout << "Invalid discount rate. Must be between 0 and 1." << endl;
            return price;
        }
        double discountedPrice = price * (1 - discountRate);
        cout << "Applying " << (discountRate * 100) << "% discount to " << name 
             << ". New price: $" << fixed << setprecision(2) << discountedPrice << endl;
        return discountedPrice;
    }
};

// Template class for InventoryList
template <typename T>
class InventoryList {
private:
    vector<T*> items;

public:
    ~InventoryList() {
        for (auto item : items) {
            delete item;
        }
    }

    // Add item to inventory
    void addItem(T* item) {
        items.push_back(item);
        cout << "Item added to inventory: " << item->getName() << endl;
    }

    // Remove item from inventory
    bool removeItem(int id) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if ((*it)->getId() == id) {
                cout << "Removing item from inventory: " << (*it)->getName() << endl;
                delete *it;
                items.erase(it);
                return true;
            }
        }
        cout << "Item with ID " << id << " not found in inventory." << endl;
        return false;
    }

    // Find item by ID
    T* findItem(int id) {
        for (auto item : items) {
            if (item->getId() == id) {
                return item;
            }
        }
        return nullptr;
    }

    // Display all items in inventory
    void displayAll() const {
        if (items.empty()) {
            cout << "Inventory is empty." << endl;
            return;
        }
        cout << "===== INVENTORY LIST =====" << endl;
        for (const auto& item : items) {
            item->displayInfo();
            cout << "------------------------" << endl;
        }
    }

    // Get number of items in inventory
    size_t getCount() const {
        return items.size();
    }

    // Get item by index
    T* getItem(size_t index) {
        if (index < items.size()) {
            return items[index];
        }
        return nullptr;
    }
};

// ShoppingCart class
class ShoppingCart : public Discountable {
private:
    vector<Product*> items;
    double totalPrice;

public:
    ShoppingCart() : totalPrice(0) {}

    ~ShoppingCart() {
        // We don't delete products here as they are owned by inventory
        items.clear();
    }

    // Add item to cart (operator overloading)
    ShoppingCart& operator+=(Product* product) {
        if (product->getStock() <= 0) {
            cout << "Cannot add " << product->getName() << " to cart: Out of stock." << endl;
            return *this;
        }
        
        items.push_back(product);
        totalPrice += product->getPrice();
        cout << "Added to cart: " << product->getName() << " ($" << fixed << setprecision(2) 
             << product->getPrice() << ")" << endl;
        return *this;
    }

    // Remove item from cart
    bool removeItem(int productId) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if ((*it)->getId() == productId) {
                totalPrice -= (*it)->getPrice();
                cout << "Removed from cart: " << (*it)->getName() << endl;
                items.erase(it);
                return true;
            }
        }
        cout << "Product with ID " << productId << " not found in cart." << endl;
        return false;
    }

    // Calculate total price
    void calculateTotal() {
        totalPrice = 0;
        for (const auto& item : items) {
            totalPrice += item->getPrice();
        }
    }

    // Display cart contents
    void displayCart() const {
        if (items.empty()) {
            cout << "Shopping cart is empty." << endl;
            return;
        }
        cout << "===== SHOPPING CART =====" << endl;
        for (const auto& item : items) {
            cout << *item << endl;
        }
        cout << "Total: $" << fixed << setprecision(2) << totalPrice << endl;
        cout << "=========================" << endl;
    }

    // Implement Discountable interface
    double applyDiscount(double discountRate) override {
        if (discountRate < 0 || discountRate > 1) {
            cout << "Invalid discount rate. Must be between 0 and 1." << endl;
            return totalPrice;
        }
        double discountedTotal = totalPrice * (1 - discountRate);
        cout << "Applying " << (discountRate * 100) << "% discount to entire cart. " 
             << "New total: $" << fixed << setprecision(2) << discountedTotal << endl;
        return discountedTotal;
    }

    // Getter for items
    const vector<Product*>& getItems() const {
        return items;
    }

    // Getter for total price
    double getTotalPrice() const {
        return totalPrice;
    }

    // Clear cart
    void clear() {
        items.clear();
        totalPrice = 0;
        cout << "Shopping cart cleared." << endl;
    }
};

// Order class
class Order {
private:
    static int nextOrderId;
    int orderId;
    vector<Product*> items;
    double totalAmount;
    string orderDate;

public:
    Order(const vector<Product*>& products, double total)
        : items(products), totalAmount(total) {
        orderId = nextOrderId++;
        
        // Set current date
        time_t now = time(0);
        orderDate = ctime(&now);
        // Remove newline character
        orderDate = orderDate.substr(0, orderDate.length() - 1);
    }

    // Display order details
    void displayOrder() const {
        cout << "===== ORDER DETAILS =====" << endl;
        cout << "Order ID: " << orderId << endl;
        cout << "Date: " << orderDate << endl;
        cout << "Items:" << endl;
        for (const auto& item : items) {
            cout << " - " << item->getName() << " ($" << fixed << setprecision(2) << item->getPrice() << ")" << endl;
        }
        cout << "Total Amount: $" << fixed << setprecision(2) << totalAmount << endl;
        cout << "=========================" << endl;
    }

    // Process order (update stock)
    void processOrder() {
        for (auto& item : items) {
            item->updateStock(-1); // Reduce stock by 1 for each item
        }
        cout << "Order processed successfully. Stock updated." << endl;
    }

    // Getter for order ID
    int getOrderId() const {
        return orderId;
    }
};

// Initialize static member
int Order::nextOrderId = 1000;

// Main function to demonstrate the system
int main() {
    cout << "===== E-COMMERCE PRODUCT MANAGEMENT SYSTEM =====" << endl << endl;

    // Create inventory
    InventoryList<Product> inventory;

    // Create some products
    Electronics* laptop = new Electronics(1, "Laptop", 999.99, 10, "High-performance laptop", 24, 65.5);
    Electronics* smartphone = new Electronics(2, "Smartphone", 699.99, 15, "Latest smartphone model", 12, 8.2);
    Clothing* tshirt = new Clothing(3, "T-Shirt", 29.99, 50, "Cotton t-shirt", "M", "Cotton", "Blue");
    Clothing* jeans = new Clothing(4, "Jeans", 59.99, 30, "Denim jeans", "32", "Denim", "Black");

    // Add products to inventory
    inventory.addItem(laptop);
    inventory.addItem(smartphone);
    inventory.addItem(tshirt);
    inventory.addItem(jeans);

    cout << endl;

    // Display inventory
    inventory.displayAll();

    cout << endl;

    // Create shopping cart
    ShoppingCart cart;

    // Add items to cart using overloaded += operator
    cart += laptop;
    cart += smartphone;
    cart += tshirt;

    cout << endl;

    // Display cart contents
    cart.displayCart();

    cout << endl;

    // Test discount application (interface implementation)
    cout << "Testing discount application:" << endl;
    laptop->applyDiscount(0.1); // 10% discount on laptop
    cart.applyDiscount(0.15);   // 15% discount on entire cart

    cout << endl;

    // Test product comparison (operator overloading)
    cout << "Testing product comparison:" << endl;
    if (*laptop == *smartphone) {
        cout << "Laptop and smartphone are the same product." << endl;
    } else {
        cout << "Laptop and smartphone are different products." << endl;
    }

    // Test cloning a product and comparing
    Electronics* anotherLaptop = new Electronics(1, "Laptop", 999.99, 5, "High-performance laptop", 24, 65.5);
    if (*laptop == *anotherLaptop) {
        cout << "The two laptops are the same product (same ID)." << endl;
    }

    cout << endl;

    // Create an order
    Order order(cart.getItems(), cart.getTotalPrice());
    order.displayOrder();
    order.processOrder();

    cout << endl;

    // Display updated inventory
    cout << "Updated inventory after order:" << endl;
    inventory.displayAll();

    cout << endl;

    // Test removing an item from inventory
    inventory.removeItem(2); // Remove smartphone

    cout << endl;

    // Display final inventory
    cout << "Final inventory:" << endl;
    inventory.displayAll();

    // Clean up
    delete anotherLaptop;

    cout << "===== SYSTEM DEMONSTRATION COMPLETE =====" << endl;

    return 0;
}