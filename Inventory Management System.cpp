#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include<cstdlib>
using namespace std;

vector<string> splitString(string str, char delimiter) 
{
    vector<string> tokens;
    string current = "";
    for (int i = 0; i < (int)str.length(); i++) 
    {
        if (str[i] == delimiter) 
        {
            tokens.push_back(current);
            current = "";
        } 
        else 
        {
            current = current + str[i];
        }
    }
    tokens.push_back(current);
    return tokens;
}

string padRight(string str, int width) 
{
    while ((int)str.length() < width) 
    {
        str = str + " ";
    }
    return str;
}

void printLine(char c, int count) 
{
    for (int i = 0; i < count; i++) 
    {
        cout << c;
    }
    cout << "\n";
}

void clearScreen() 
{
    system("CLS");  
    system("clear"); 
}

class Product {
protected:
    int productID;
    string productName;
    string supplier;
    double price;
    int stockLevel;
    int reorderLevel;
    string category;

public:

Product(int id = 0, string name = "", string sup = "", double pr = 0.0, int stock = 0, int reorder = 0, string cat = "General") : productID(id), productName(name), supplier(sup), price(pr), stockLevel(stock), reorderLevel(reorder), category(cat) {}

    virtual ~Product() {}

    virtual void displayDetails() const 
    {
        cout << "\n";
        printLine('=', 70);

        cout << "  PRODUCT DETAILS\n";
        
        printLine('=', 70);

        cout << "  Product ID      : " << productID << "\n";
        cout << "  Name            : " << productName << "\n";
        cout << "  Category        : " << category << "\n";
        cout << "  Supplier        : " << supplier << "\n";
        cout << "  Price           : $" << to_string(price) << "\n";
        cout << "  Stock Level     : " << stockLevel << " units\n";
        cout << "  Reorder Level   : " << reorderLevel << " units\n";
        cout << "  Status          : " << getStockStatus() << "\n";
        printLine('=', 70);
    }

    virtual string getProductType() const 
    {
        return "General Product";
    }

    int getProductID() const
    { 
        return productID; 
    }

    string getProductName() const
    { 
        return productName; 
    }

    string getSupplier() const 
    { 
        return supplier; 
    }

    double getPrice() const 
    { 
        return price; 
    }

    int getStockLevel() const 
    { 
        return stockLevel; 
    }

    int getReorderLevel() const 
    { 
        return reorderLevel; 
    }

    string getCategory() const 
    { 
        return category; 
    }

    void setStockLevel(int stock) 
    { 
        stockLevel = stock; 
    }

    void setPrice(double pr) 
    { 
        price = pr; 
    }

    void setReorderLevel(int reorder) 
    { 
        reorderLevel = reorder; 
    }

    void setSupplier(string sup) 
    {
        supplier = sup; 
    }

    bool needsReorder() const 
    {
        return stockLevel <= reorderLevel;
    }

    string getStockStatus() const 
    {
        if (stockLevel == 0) 
        {
            return "OUT OF STOCK";
        }
        else if(needsReorder()) 
        {
            return "LOW STOCK - REORDER NEEDED";
        }
        else 
        {
            return "IN STOCK";
        }
    }

    void addStock(int quantity) 
    {
        stockLevel = stockLevel + quantity;
    }

    bool removeStock(int quantity) 
    {
        if (stockLevel >= quantity) 
        {
            stockLevel = stockLevel - quantity;
            return true;
        }
        return false;
    }

    virtual string toFileString() const 
    {
        return "GENERAL|" + to_string(productID) + "|" + productName + "|" + supplier + "|" + to_string(price) + "|" + to_string(stockLevel) + "|" + to_string(reorderLevel);
    }
};

class Electronics : public Product{
private:
    int warrantyMonths;
    string brand;

public:
    Electronics(int id = 0, string name = "", string sup = "", double pr = 0.0, int stock = 0, int reorder = 0, int warranty = 12, string br = "Generic") : Product(id, name, sup, pr, stock, reorder, "Electronics"),warrantyMonths(warranty), brand(br) {}

    void displayDetails() const override {
        cout << "\n";
        printLine('=', 70);
        cout << "  ELECTRONICS PRODUCT DETAILS\n";
        printLine('=', 70);

        cout << "  Product ID      : " << productID << "\n";
        cout << "  Name            : " << productName << "\n";
        cout << "  Category        : Electronics\n";
        cout << "  Brand           : " << brand << "\n";
        cout << "  Supplier        : " << supplier << "\n";
        cout << "  Price           : $" << to_string(price) << "\n";
        cout << "  Warranty        : " << warrantyMonths << " months\n";
        cout << "  Stock Level     : " << stockLevel << " units\n";
        cout << "  Reorder Level   : " << reorderLevel << " units\n";
        cout << "  Status          : " << getStockStatus() << "\n";

        printLine('=', 70);
    }

    string getProductType() const override 
    {
        return "Electronics";
    }

    int getWarranty() const 
    { 
        return warrantyMonths; 
    }

    string getBrand() const 
    { 
        return brand; 
    }

    string toFileString() const override 
    {
        return "ELECTRONICS|" + to_string(productID) + "|" + productName + "|" + supplier + "|" + to_string(price) + "|" + to_string(stockLevel) + "|" + to_string(reorderLevel) + "|" + to_string(warrantyMonths) + "|" + brand;
    }
};

class Perishable : public Product {
private:
    string expiryDate;
    int shelfLifeDays;

public:
    Perishable(int id = 0, string name = "", string sup = "", double pr = 0.0, int stock = 0, int reorder = 0, string expiry = "N/A", int shelf = 30) : Product(id, name, sup, pr, stock, reorder, "Perishable"), expiryDate(expiry), shelfLifeDays(shelf) {}

    void displayDetails() const override {
        cout << "\n";
        printLine('=', 70);

        cout << "  PERISHABLE PRODUCT DETAILS\n";
        printLine('=', 70);
        cout << "  Product ID      : " << productID << "\n";
        cout << "  Name            : " << productName << "\n";
        cout << "  Category        : Perishable Goods\n";
        cout << "  Supplier        : " << supplier << "\n";
        cout << "  Price           : $" << to_string(price) << "\n";
        cout << "  Expiry Date     : " << expiryDate << "\n";
        cout << "  Shelf Life      : " << shelfLifeDays << " days\n";
        cout << "  Stock Level     : " << stockLevel << " units\n";
        cout << "  Reorder Level   : " << reorderLevel << " units\n";
        cout << "  Status          : " << getStockStatus() << "\n";

        printLine('=', 70);
    }

    string getProductType() const override 
    {
        return "Perishable";
    }

    string getExpiryDate() const 
    { 
        return expiryDate; 
    }

    int getShelfLife() const 
    { 
        return shelfLifeDays; 
    }

    string toFileString() const override 
    {
        return "PERISHABLE|" + to_string(productID) + "|" + productName + "|" + supplier + "|" + to_string(price) + "|" + to_string(stockLevel) + "|" + to_string(reorderLevel) + "|" + expiryDate + "|" + to_string(shelfLifeDays);
    }
};

class Furniture : public Product {
private:
    string material;
    string dimensions;

public:
    Furniture(int id = 0, string name = "", string sup = "", double pr = 0.0, int stock = 0, int reorder = 0, string mat = "Wood", string dim = "Standard") : Product(id, name, sup, pr, stock, reorder, "Furniture"), material(mat), dimensions(dim) {}

    void displayDetails() const override 
    {
        cout << "\n";
        printLine('=', 70);
        cout << "  FURNITURE PRODUCT DETAILS\n";
        printLine('=', 70);

        cout << "  Product ID      : " << productID << "\n";
        cout << "  Name            : " << productName << "\n";
        cout << "  Category        : Furniture\n";
        cout << "  Material        : " << material << "\n";
        cout << "  Dimensions      : " << dimensions << "\n";
        cout << "  Supplier        : " << supplier << "\n";
        cout << "  Price           : $" << to_string(price) << "\n";
        cout << "  Stock Level     : " << stockLevel << " units\n";
        cout << "  Reorder Level   : " << reorderLevel << " units\n";
        cout << "  Status          : " << getStockStatus() << "\n";

        printLine('=', 70);
    }

    string getProductType() const override 
    {
        return "Furniture";
    }

    string getMaterial() const 
    { 
        return material; 
    }

    string getDimensions() const 
    { 
        return dimensions; 
    }

    string toFileString() const override 
    {
        return "FURNITURE|" + to_string(productID) + "|" + productName + "|" + supplier + "|" + to_string(price) + "|" + to_string(stockLevel) + "|" + to_string(reorderLevel) + "|" + material + "|" + dimensions;
    }
};

class Transaction {
private:
    int transactionID;
    int productID;
    string productName;
    string type;
    int quantity;
    string date;
    double amount;

public:
    Transaction(int tID, int pID, string pName, string t, int qty, string d, double amt) : transactionID(tID), productID(pID), productName(pName), type(t), quantity(qty), date(d), amount(amt) {}

    string toFileString() const 
    {
        return to_string(transactionID) + "|" + to_string(productID) + "|" + productName + "|" + type + "|" + to_string(quantity) + "|" + date + "|" + to_string(amount);
    }

    void display() const 
    {
        cout << "  " << padRight(to_string(transactionID), 8) << padRight(to_string(productID), 8) << padRight(productName, 25) << padRight(type, 12) << padRight(to_string(quantity), 10) << padRight(date, 15) << "$" << to_string(amount) << "\n";
    }
};

class WarehouseSystem {
private:
    vector<Product*> inventory;
    vector<Transaction> transactions;
    int nextProductID;
    int nextTransactionID;
    string username;
    string password;

    void clearInputBuffer() 
    {
        cin.clear();
        while (cin.get() != '\n');
    }

    string getCurrentDateTime() 
    {
        time_t now = time(0);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));

        return string(buffer);
    }

    int getValidatedInt(const string& prompt) 
    {
        int value;
        while (true) 
        {
            cout << "  " << prompt;

            if (cin >> value && value >= 0) 
            {
                clearInputBuffer();
                return value;
            }

            cout << "  [ERROR] Invalid input. Please enter a positive number.\n";
            clearInputBuffer();
        }
    }

    double getValidatedDouble(const string &prompt) 
    {
        double value;
        while (true) 
        {
            cout << "  " << prompt;
            if (cin >> value && value >= 0) 
            {
                clearInputBuffer();
                return value;
            }

            cout << "  [ERROR] Invalid input. Please enter a positive number.\n";
            clearInputBuffer();
        }
    }

    string getValidatedString(const string &prompt) 
    {
        string value;
        cout << "  " << prompt;
        getline(cin, value);

        while (value.empty()) 
        {
            cout << "  [ERROR] Input cannot be empty. Try again: ";
            getline(cin, value);
        }
        return value;
    }

public:
    WarehouseSystem() : nextProductID(1001), nextTransactionID(1), username("admin"), password("admin123") 
    {
        loadFromFile();
    }

    ~WarehouseSystem() 
    {
        for (Product* p : inventory) 
        {
            delete p;
        }

        inventory.clear();
    }

    bool login() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "                    WAREHOUSE LOGIN SYSTEM\n";
        printLine('=', 70);
        cout << "\n";

        string user;
        string pass;

        cout << "  Username: ";
        cin >> user;

        cout << "  Password: ";
        cin >> pass;

        if (user == username && pass == password) 
        {
            cout << "\n  [SUCCESS] Login successful! Welcome, " << user << "!\n";
            cout << "  Press Enter to continue ";

            clearInputBuffer();
            cin.get();

            return true;
        } 
        else 
        {
            cout << "\n  [ERROR] Invalid credentials!\n";
            cout << "  Press Enter to try again";

            clearInputBuffer();
            cin.get();

            return false;
        }
    }

    void saveToFile() {
        ofstream productFile("warehouse_products.dat");
        if (productFile.is_open()) 
        {
            for (const Product *p : inventory) 
            {
                productFile << p->toFileString() << "\n";
            }

            productFile.close();
        }

        ofstream transFile("warehouse_transactions.dat");
        if (transFile.is_open()) 
        {
            for (const Transaction& t : transactions) 
            {
                transFile << t.toFileString() << "\n";
            }
            transFile.close();
        }

        ofstream stateFile("warehouse_state.dat");
        if (stateFile.is_open()) 
        {
            stateFile << nextProductID << "\n" << nextTransactionID << "\n";
            stateFile.close();
        }
    }

    void loadFromFile() 
    {
        ifstream stateFile("warehouse_state.dat");
        if (stateFile.is_open()) 
        {
            stateFile >> nextProductID >> nextTransactionID;
            stateFile.close();
        }

        ifstream productFile("warehouse_products.dat");
        if (productFile.is_open()) 
        {
            string line;
            while (getline(productFile, line)) 
            {
                vector<string> tokens = splitString(line, '|');

                if (tokens.size() < 7)
                {
                    continue;
                }

                int id = stoi(tokens[1]);
                string name = tokens[2];
                string supplier = tokens[3];
                double price = stod(tokens[4]);
                int stock = stoi(tokens[5]);
                int reorder = stoi(tokens[6]);

                if (tokens[0] == "ELECTRONICS" && tokens.size() >= 9) 
                {
                    int warranty = stoi(tokens[7]);
                    string brand = tokens[8];

                    inventory.push_back(new Electronics(id, name, supplier, price, stock, reorder, warranty, brand));
                } 

                else if (tokens[0] == "PERISHABLE" && tokens.size() >= 9) 
                {
                    string expiry = tokens[7];
                    int shelf = stoi(tokens[8]);

                    inventory.push_back(new Perishable(id, name, supplier, price, stock, reorder, expiry, shelf));
                } 

                else if (tokens[0] == "FURNITURE" && tokens.size() >= 9) 
                {
                    string material = tokens[7];
                    string dimensions = tokens[8];

                    inventory.push_back(new Furniture(id, name, supplier, price, stock, reorder, material, dimensions));
                } 
                else 
                {
                    inventory.push_back(new Product(id, name, supplier, price, stock, reorder));
                }
            }
            productFile.close();
        }

        ifstream transFile("warehouse_transactions.dat");
        if (transFile.is_open()) 
        {
            string line;
            while (getline(transFile, line)) 
            {
                vector<string> tokens = splitString(line, '|');

                if (tokens.size() >= 7) 
                {
                    transactions.push_back(Transaction(stoi(tokens[0]), stoi(tokens[1]), tokens[2], tokens[3], stoi(tokens[4]), tokens[5], stod(tokens[6])));
                }
            }
            transFile.close();
        }
    }

    void addProduct() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "  ADD NEW PRODUCT\n";
        printLine('=', 70);
        cout << "\n";

        cout << "  Select Product Category:\n";
        cout << "  1. General Product\n";
        cout << "  2. Electronics\n";
        cout << "  3. Perishable Goods\n";
        cout << "  4. Furniture\n";
        cout << "  0. Cancel\n\n";

        int choice = getValidatedInt("Enter choice: ");

        cin.ignore(10000, '\n');

        if (choice == 0)
        {
            return;
        }

        string name = getValidatedString("Product Name: ");
        string supplier = getValidatedString("Supplier: ");
        double price = getValidatedDouble("Price ($): ");
        int stock = getValidatedInt("Initial Stock: ");
        int reorder = getValidatedInt("Reorder Level: ");

        Product *newProduct = nullptr;

        switch (choice) 
        {
            case 1:
                newProduct = new Product(nextProductID, name, supplier, price, stock, reorder);
                break;

            case 2: 
            {
                int warranty = getValidatedInt("Warranty (months): ");
                string brand = getValidatedString("Brand: ");

                newProduct = new Electronics(nextProductID, name, supplier, price, stock, reorder, warranty, brand);
                break;
            }
            case 3: 
            {
                string expiry = getValidatedString("Expiry Date (YYYY-MM-DD): ");
                int shelf = getValidatedInt("Shelf Life (days): ");

                newProduct = new Perishable(nextProductID, name, supplier, price, stock, reorder, expiry, shelf);

                break;
            }
            case 4: 
            {
                string material = getValidatedString("Material: ");
                string dimensions = getValidatedString("Dimensions: ");

                newProduct = new Furniture(nextProductID, name, supplier, price, stock, reorder, material, dimensions);

                break;
            }
            default:
                cout << "\n  [ERROR] Invalid choice!\n";
                return;
        }

        if (newProduct) 
        {
            inventory.push_back(newProduct);
            nextProductID++;

            saveToFile();

            cout << "\n  [SUCCESS] Product added successfully! ID: " << newProduct->getProductID() << "\n";
        }

        cout << "\n  Press Enter to continue";
        cin.get();
    }

    void viewAllProducts() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "  INVENTORY LIST\n";
        printLine('=', 70);
        cout << "\n";

        if (inventory.empty()) 
        {
            cout << "  No products in inventory.\n";
        } 
        else 
        {
            cout << "  " << padRight("ID", 8) << padRight("Name", 25) << padRight("Category", 15) << padRight("Stock", 10) << padRight("Status", 12) << "\n";
            cout << "  ";
            printLine('-', 68);

            for (const Product* p : inventory) 
            {
                cout << "  " << padRight(to_string(p->getProductID()), 8) << padRight(p->getProductName(), 25) << padRight(p->getCategory(), 15) << padRight(to_string(p->getStockLevel()), 10);
                
                if (p->getStockLevel() == 0)
                {
                    cout << "OUT OF STOCK\n";
                }

                else if (p->needsReorder())
                {
                    cout << "LOW STOCK\n";
                }

                else
                {
                    cout << "IN STOCK\n";
                }
            }
        }

        cout << "\n  Press Enter to continue";
        cin.get();
    }

    void searchProduct() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "  SEARCH PRODUCT\n";
        printLine('=', 70);
        cout << "\n";

        int id = getValidatedInt("Enter Product ID: ");

        Product *product = findProductByID(id);
        if (product) 
        {
            product->displayDetails();
        } 
        else 
        {
            cout << "\n  [ERROR] Product not found!\n";
        }

        cout << "\n  Press Enter to continue";
        cin.get();
    }

    void updateStock() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "  UPDATE STOCK\n";
        printLine('=', 70);
        cout << "\n";

        int id = getValidatedInt("Enter Product ID: ");
        Product *product = findProductByID(id);

        if (!product) 
        {
            cout << "\n  [ERROR] Product not found!\n";
            cout << "\n  Press Enter to continue ";
            cin.get();
            return;
        }

        cout << "\n  Current Stock: " << product->getStockLevel() << " units\n\n";
        cout << "  1. Add Stock (Stock In)\n";
        cout << "  2. Remove Stock (Stock Out)\n";
        cout << "  0. Cancel\n\n";

        int choice = getValidatedInt("Enter choice: ");

        if (choice == 0)
        {
            return;
        }

        int quantity = getValidatedInt("Enter quantity: ");

        if (choice == 1) 
        {
            product->addStock(quantity);
            double amount = quantity * product->getPrice();

            transactions.push_back(Transaction(nextTransactionID++, id, product->getProductName(), "STOCK_IN", quantity, getCurrentDateTime(), amount));
            cout << "\n  [SUCCESS] Stock added successfully!\n";
        } 
        else if (choice == 2) 
        {
            if (product->removeStock(quantity)) 
            {
                double amount = quantity * product->getPrice();
                transactions.push_back(Transaction(nextTransactionID++, id, product->getProductName(), "STOCK_OUT", quantity, getCurrentDateTime(), amount));
                cout << "\n  [SUCCESS] Stock removed successfully!\n";
            } 
            else 
            {
                cout << "\n  [ERROR] Insufficient stock!\n";
            }
        }

        saveToFile();
        cout << "\n  New Stock Level: " << product->getStockLevel() << " units\n";
        cout << "\n  Press Enter to continue ";
        cin.get();
    }

    void generateReorderAlerts() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "  REORDER ALERTS\n";
        printLine('=', 70);
        cout << "\n";

        bool hasAlerts = false;
        for (const Product* p : inventory) 
        {
            if (p->needsReorder()) 
            {
                hasAlerts = true;
                cout << "  [ALERT] Product ID: " << p->getProductID() << "\n";
                cout << "          Name: " << p->getProductName() << "\n";
                cout << "          Current Stock: " << p->getStockLevel() << " units\n";
                cout << "          Reorder Level: " << p->getReorderLevel() << " units\n";
                cout << "          Supplier: " << p->getSupplier() << "\n";
                cout << "  ";
                printLine('-', 68);
            }
        }

        if (!hasAlerts) 
        {
            cout << "  No reorder alerts. All products are sufficiently stocked.\n";
        }

        cout << "\n  Press Enter to continue ";
        cin.get();
    }

    void viewTransactions() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "  TRANSACTION HISTORY\n";
        printLine('=', 70);
        cout << "\n";

        if (transactions.empty()) 
        {
            cout << "  No transactions recorded.\n";
        } 
        else 
        {
            cout << "  " << padRight("Trans#", 8) << padRight("Prod#", 8) << padRight("Product", 25) << padRight("Type", 12) << padRight("Quantity", 10) << padRight("Date", 15) << "Amount\n";
            cout << "  ";
            printLine('-', 100);

            for (const Transaction &t : transactions) 
            {
                t.display();
            }
        }

        cout << "\n  Press Enter to continue ";
        cin.get();
    }

    void deleteProduct() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "  DELETE PRODUCT\n";
        printLine('=', 70);
        cout << "\n";

        int id = getValidatedInt("Enter Product ID to delete: ");

        for (auto it = inventory.begin(); it != inventory.end(); ++it) 
        {
            if ((*it)->getProductID() == id) 
            {
                cout << "\n  Deleting: " << (*it)->getProductName() << "\n";
                delete *it;

                inventory.erase(it);
                saveToFile();

                cout << "\n  [SUCCESS] Product deleted successfully!\n";
                cout << "\n  Press Enter to continue";
                cin.get();

                return;
            }
        }

        cout << "\n  [ERROR] Product not found!\n";
        cout << "\n  Press Enter to continue ";
        cin.get();
    }

    Product *findProductByID(int id) 
    {
        for (Product *p : inventory) 
        {
            if (p->getProductID() == id) 
            {
                return p;
            }
        }
        return nullptr;
    }

    void displayMenu() 
    {
        clearScreen();
        cout << "\n";
        printLine('=', 70);
        cout << "               WAREHOUSE INVENTORY MANAGEMENT SYSTEM\n";
        printLine('=', 70);
        cout << "\n";

        cout << "  1.  Add New Product\n";
        cout << "  2.  View All Products\n";
        cout << "  3.  Search Product by ID\n";
        cout << "  4.  Update Stock Levels\n";
        cout << "  5.  Generate Reorder Alerts\n";
        cout << "  6.  View Transaction History\n";
        cout << "  7.  Delete Product\n";
        cout << "  8.  Save & Exit\n";

        cout << "\n";
        printLine('=', 70);
    }

    void run() {
        while (!login());

        int choice;
        do {
            displayMenu();
            choice = getValidatedInt("\n  Enter your choice: ");

            switch (choice) 
            {
                case 1: 
                addProduct(); 
                break;

                case 2: 
                viewAllProducts(); 
                break;

                case 3: 
                searchProduct(); 
                break;

                case 4: 
                updateStock(); 
                break;

                case 5: 
                generateReorderAlerts(); 
                break;

                case 6: 
                viewTransactions(); 
                break;

                case 7: 
                deleteProduct(); 
                break;

                case 8:
                    cout << "\n  Saving data\n";
                    saveToFile();

                    cout << "  [SUCCESS] All data saved successfully.\n";
                    cout << "  Exiting system\n";
                    break;

                default:
                    cout << "\n  [ERROR] Invalid choice! Try again.\n";
                    cout << "  Press Enter to continue ";
                    cin.get();
            }
        } while (choice != 8);
    }
};

int main() {
    WarehouseSystem system;
    system.run();
    return 0;
}

