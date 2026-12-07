#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// ===================== MENU =====================

class Menu {
private:
    string drink_id;
    string drink_name;
    char size;
    double price;
    string type;

public:
    Menu() {
        drink_id = "N/A";
        drink_name = "N/A";
        size = 'M';
        price = 0;
        type = "Ice";
    }

    Menu(string id, string name, char s, double p, string t) {
        drink_id = id;
        drink_name = name;
        size = s;
        price = p;
        type = t;
    }

    string getDrinkID() { 
        return drink_id; 
    }

    string getDrinkName() { 
        return drink_name; 
    }

    char getSize() { 
        return size; 
    }

    double getPrice() { 
        return price; 
    }

    string getType() { 
        return type; 
    }

    void setDrinkName(string name) { 
        drink_name = name; 
    }

    void setSize(char s) { 
        size = s; 
    }

    bool setPrice(double p) { 
        if (p <= 0) {
            return false;
        }
        price = p;
        return true;
    }

    void setType(string t) { 
        type = t; 
    }

    void displayMenu() {
        cout << "ID: " << drink_id
             << " | Drink: " << drink_name
             << " | Size: " << size
             << " | Price: $" << price
             << " | Type: " << type << endl;
    }
};

// One node stores one Menu object.
struct MenuNode {
    Menu data;
    MenuNode* next;

    MenuNode(Menu newMenu) {
        data = newMenu;
        next = nullptr;
    }
};


// ===================== INVENTORY =====================

class Inventory {
private:
    int coffee_pack;
    int tea_pack;
    int matcha_pack;
    int honey_jar;
    int sugar_sachet;
    int milk_bottle;
    int lemon;

public:
    Inventory() {
        coffee_pack = 0;
        tea_pack = 0;
        matcha_pack = 0;
        honey_jar = 0;
        sugar_sachet = 0;
        milk_bottle = 0;
        lemon = 0;
    }

    bool isValidItem(string item) {
        return item == "coffee" || item == "tea" || item == "matcha" ||
               item == "honey" || item == "sugar" || item == "milk" ||
               item == "lemon";
    }

    int getStock(string item) {

        if (item == "coffee") {
            return coffee_pack;
        }

        if (item == "tea") {
            return tea_pack;
        }

        if (item == "matcha") {
            return matcha_pack;
        }

        if (item == "honey") {
            return honey_jar;
        }

        if (item == "sugar") {
            return sugar_sachet;
        }

        if (item == "milk") {
            return milk_bottle;
        }

        if (item == "lemon") {
            return lemon;
        }
        return -1;
    }

    void setStock(string item, int quantity) {
        if (item == "coffee") coffee_pack = quantity;
        else if (item == "tea") tea_pack = quantity;
        else if (item == "matcha") matcha_pack = quantity;
        else if (item == "honey") honey_jar = quantity;
        else if (item == "sugar") sugar_sachet = quantity;
        else if (item == "milk") milk_bottle = quantity;
        else if (item == "lemon") lemon = quantity;
    }

    void addInventory(string item, int quantity) {
        if (!isValidItem(item) || quantity <= 0) {
            cout << "Invalid item or quantity.\n";
            return;
        }

        int currentStock = getStock(item);
        setStock(item, currentStock + quantity);
        cout << "Inventory updated.\n";
    }

    void updateInventory(string item, int quantity) {
        if (!isValidItem(item) || quantity < 0) {
            cout << "Invalid item or quantity.\n";
            return;
        }

        setStock(item, quantity);
        cout << "Inventory updated.\n";
    }

    void checkInventory(string item) {
        if (!isValidItem(item)) {
            cout << "Item not found.\n";
            return;
        }

        int stock = getStock(item);
        cout << item << ": " << stock << " units";

        if (stock == 0) cout << " (OUT OF STOCK)";
        else if (stock <= 5) cout << " (LOW STOCK)";
        else cout << " (OK)";

        cout << endl;
    }

    void viewInventory() {
        checkInventory("coffee");
        checkInventory("tea");
        checkInventory("matcha");
        checkInventory("honey");
        checkInventory("sugar");
        checkInventory("milk");
        checkInventory("lemon");
    }

    // ---------- INVENTORY CSV ----------

    void saveInventoryToCSV() {
        ofstream file("inventory.csv");

        if (!file.is_open()) {
            cout << "Cannot save inventory.csv\n";
            return;
        }

        file << "item,quantity\n";
        file << "coffee," << coffee_pack << "\n";
        file << "tea," << tea_pack << "\n";
        file << "matcha," << matcha_pack << "\n";
        file << "honey," << honey_jar << "\n";
        file << "sugar," << sugar_sachet << "\n";
        file << "milk," << milk_bottle << "\n";
        file << "lemon," << lemon << "\n";
    }

    void loadInventoryFromCSV() {
        ifstream file("inventory.csv");

        if (!file.is_open()) {
            cout << "No inventory.csv found. Starting with empty inventory.\n";
            return;
        }

        string line;
        getline(file, line);   // skip the header line

        while (getline(file, line)) {
            if (!line.empty() && line[line.size() - 1] == '\r') {
                line.erase(line.size() - 1);   // remove Windows line ending
            }

            int comma = line.find(',');
            if (comma == -1) {
                cout << "Skipped bad record: " << line << endl;
                continue;
            }

            string item = line.substr(0, comma);
            string quantityText = line.substr(comma + 1);

            // Check ingredient name
            if (!isValidItem(item)) {
                cout << "Skipped invalid ingredient: " << line << endl;
                continue;
            }

            // Check quantity: digits only, so no letters, minus sign or decimal point
            bool valid = !quantityText.empty() && quantityText.size() <= 9;
            for (int i = 0; i < (int)quantityText.size(); i++) {
                if (quantityText[i] < '0' || quantityText[i] > '9') {
                    valid = false;
                }
            }

            if (!valid) {
                cout << "Skipped invalid quantity: " << line << endl;
                continue;
            }

            setStock(item, stoi(quantityText));
        }

        cout << "Inventory loaded from inventory.csv\n";
    }
};

  


// ===================== ORDER ITEM =====================

class OrderItem {
private:
    string drink_id;
    char size;
    int quantity;
    double unit_price;

public:
    OrderItem() {
        drink_id = "N/A";
        size = 'M';
        quantity = 0;
        unit_price = 0;
    }

    OrderItem(string id, char s, int q, double price) {
        drink_id = id;
        size = s;
        quantity = q;
        unit_price = price;
    }

    string getDrinkID() { return drink_id; }
    char getSize() { return size; }
    int getQuantity() { return quantity; }
    double getUnitPrice() { return unit_price; }

    bool setQuantity(int q) {
        if (q <= 0) return false;
        quantity = q;
        return true;
    }

    double calculateSubtotal() {
        return quantity * unit_price;
    }

    void displayItem() {
        cout << drink_id << " | Size: " << size
             << " | Quantity: " << quantity
             << " | Unit price: $" << unit_price
             << " | Subtotal: $" << calculateSubtotal() << endl;
    }
};

// One order can contain many order items.
struct OrderItemNode {
    OrderItem data;
    OrderItemNode* next;

    OrderItemNode(OrderItem item) {
        data = item;
        next = nullptr;
    }
};


// ===================== ORDER =====================

class Order {
private:
    int order_id;
    string order_date;
    string order_time;
    string staff_id;
    string status;
    double total_price;

    OrderItemNode* itemHead;

public:
    Order() {
        order_id = 0;
        order_date = "N/A";
        order_time = "N/A";
        staff_id = "N/A";
        status = "Pending";
        total_price = 0;
        itemHead = nullptr;
    }

    Order(int id, string date, string time, string staff) {
        order_id = id;
        order_date = date;
        order_time = time;
        staff_id = staff;
        status = "Pending";
        total_price = 0;
        itemHead = nullptr;
    }

    // Delete all item nodes belonging to this order.
    ~Order() {
        OrderItemNode* current = itemHead;

        while (current != nullptr) {
            OrderItemNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    int getOrderID() { return order_id; }
    string getOrderDate() { return order_date; }
    string getOrderTime() { return order_time; }
    string getStaffID() { return staff_id; }
    string getStatus() { return status; }
    void setStatusFromCSV(string savedStatus) {
        if (savedStatus == "Pending" || savedStatus == "Confirmed" ||
            savedStatus == "Cancelled" || savedStatus == "Completed")
            status = savedStatus;
    }
    void loadItemFromCSV(string id, char s, int quantity, double price) {
        if (quantity <= 0 || price <= 0) return;
        OrderItemNode* node = new OrderItemNode(OrderItem(id, s, quantity, price));
        if (itemHead == nullptr) itemHead = node;
        else {
            OrderItemNode* current = itemHead;
            while (current->next != nullptr) current = current->next;
            current->next = node;
        }
    }
    void saveItemsToCSV(ofstream& file) {
        OrderItemNode* current = itemHead;
        while (current != nullptr) {
            file << order_id << "," << current->data.getDrinkID() << ","
                 << current->data.getSize() << "," << current->data.getQuantity()
                 << "," << current->data.getUnitPrice() << "\n";
            current = current->next;
        }
    }

    double calculateTotal() {
        total_price = 0;
        OrderItemNode* current = itemHead;

        while (current != nullptr) {
            total_price += current->data.calculateSubtotal();
            current = current->next;
        }

        return total_price;
    }

    void addItem(string id, char s, int quantity, double price) {
        if (status != "Pending") {
            cout << "This order can no longer be changed.\n";
            return;
        }

        if (quantity <= 0 || price <= 0) {
            cout << "Invalid quantity or price.\n";
            return;
        }

        //Fix :Same drink must increase the exsisting line

        OrderItemNode* existing = itemHead;
        while(existing!=nullptr){
            if(existing->data.getDrinkID()==id&&existing->data.getSize()==s&&existing->data.getUnitPrice()==price){
                existing->data.setQuantity(existing->data.getQuantity() + quantity);
                cout << "item quantity increase." << endl;
                return;
            }
            existing = existing->next;
        }
        //Default
        OrderItem newItem(id, s, quantity, price);
        OrderItemNode* newNode = new OrderItemNode(newItem);

        if (itemHead == nullptr) {
            itemHead = newNode;
        } else {
            OrderItemNode* current = itemHead;

            while (current->next != nullptr) {
                current = current->next;
            }

            current->next = newNode;
        }

        cout << "Item added to order.\n";
    }

    void viewItems() {
        if (itemHead == nullptr) {
            cout << "This order has no items.\n";
            return;
        }

        OrderItemNode* current = itemHead;

        while (current != nullptr) {
            current->data.displayItem();
            current = current->next;
        }
    }

    void removeItem(string id, char s) {
        if (status != "Pending") {
            cout << "This order can no longer be changed.\n";
            return;
        }

        OrderItemNode* current = itemHead;
        OrderItemNode* previous = nullptr;

        while (current != nullptr) {
            if (current->data.getDrinkID() == id &&
                current->data.getSize() == s) {

                if (previous == nullptr) {
                    itemHead = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                cout << "Item removed.\n";
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Item not found.\n";
    }

    void updateItem(string id, char s, int newQuantity) {
        if (status != "Pending") {
            cout << "This order can no longer be changed.\n";
            return;
        }

        OrderItemNode* current = itemHead;

        while (current != nullptr) {
            if (current->data.getDrinkID() == id &&
                current->data.getSize() == s) {

                if (current->data.setQuantity(newQuantity)) {
                    cout << "Item quantity updated.\n";
                } else {
                    cout << "Invalid quantity. Quantity must be greater than 0.\n";
                }
            return;
            }

            current = current->next;
        }

        cout << "Item not found.\n";
    }

    void confirmOrder() {
        if (itemHead == nullptr) {
            cout << "Cannot confirm an empty order.\n";
            return;
        }

        if (status == "Pending") {
            status = "Confirmed";
            cout << "Order confirmed.\n";
        } else {
            cout << "Order is not pending.\n";
        }
    }

    void cancelOrder() {
        if (status == "Completed") {
            cout << "A completed order cannot be cancelled.\n";
            return;
        }
        // Fix: Cancel twice
        if(status=="Cancelled"){
            cout << "Order is already cancelled>" << endl;
            return;
        }
        status = "Cancelled";
        cout << "Order cancelled.\n";
    }

    void completeOrder() {
        if (status == "Confirmed") {
            status = "Completed";
            cout << "Order completed.\n";
        } else {
            cout << "Only confirmed orders can be completed.\n";
        }
    }

    void displayOrder() {
        cout << "\nOrder ID: " << order_id << endl;
        cout << "Date: " << order_date << endl;
        cout << "Time: " << order_time << endl;
        cout << "Staff ID: " << staff_id << endl;
        cout << "Status: " << status << endl;

        viewItems();

        cout << "Total: $" << calculateTotal() << endl;
    }
};

// The node stores a pointer to an Order.
// CoffeeShop creates and deletes the Order objects.
// CLL node: the last node points back to the first order node.
struct OrderNode {
    Order* data;
    OrderNode* next;

    OrderNode(Order* newOrder) {
        data = newOrder;
        next = nullptr;
    }
};


// ===================== STAFF =====================

class Staff {
private:
    string staff_id;
    string staff_name;
    string position;
    string working_time;

public:
    Staff() {
        staff_id = "N/A";
        staff_name = "N/A";
        position = "N/A";
        working_time = "N/A";
    }

    Staff(string id, string name, string job, string time) {
        staff_id = id;
        staff_name = name;
        position = job;
        working_time = time;
    }

    string getStaffID() { return staff_id; }
    string getStaffName() { return staff_name; }
    string getPosition() { return position; }
    string getWorkingTime() { return working_time; }

    void setStaffName(string name) { staff_name = name; }
    void setPosition(string job) { position = job; }
    void setWorkingTime(string time) { working_time = time; }

    void displayStaff() {
        cout << "Staff ID: " << staff_id << endl;
        cout << "Name: " << staff_name << endl;
        cout << "Position: " << position << endl;
        cout << "Working time: " << working_time << endl;
    }

    void updateStaff(string name, string job, string time) {
        staff_name = name;
        position = job;
        working_time = time;
    }

};

// DLL node: previous points backward and next points forward.
struct StaffNode {
    Staff data;
    StaffNode* previous;
    StaffNode* next;

    StaffNode(Staff newStaff) {
        data = newStaff;
        previous = nullptr;
        next = nullptr;
    }
};


// ===================== SALES REPORT =====================

class SalesReport {
private:
    double totalRevenue;
    int totalOrders;

public:
    SalesReport() {
        totalRevenue = 0;
        totalOrders = 0;
    }

    void calculateReport(OrderNode* orderHead) {
        totalRevenue = 0;
        totalOrders = 0;

        if (orderHead == nullptr) {
            return;
        }

        OrderNode* current = orderHead;

        do {
            if (current->data->getStatus() == "Completed") {
                totalRevenue += current->data->calculateTotal();
                totalOrders++;
            }

            current = current->next;
        } while (current != orderHead);
    }

    void displayReport() {
        cout << "\n===== SALES REPORT =====\n";
        cout << "Completed orders: " << totalOrders << endl;
        cout << "Total revenue: $" << totalRevenue << endl;
    }
};


// ===================== COFFEE SHOP =====================

class CoffeeShop {
private:
    Inventory inventory;

    // Each pointer stores the first node of a linked list.
    MenuNode* menuHead;       // SLL for menu
    StaffNode* staffHead;      // DLL for staff
    StaffNode* staffTail;
    OrderNode* orderHead;      // CLL for order history
    OrderNode* orderTail;

    // FIX
    int nextOrderID;
    int nextStaffNumber;

    string getExpectedStaffID() const {
        return "S" + to_string(nextStaffNumber);
    }

    // Accept only the three working shifts used by the staff records.
    bool isValidShift(string shift) {
        return shift == "morning" || shift == "afternoon" || shift == "evening";
    }

    // The staff member must exist, be a Cashier, and work the selected shift.
    bool isCashierStaff(string id, string shift) {
        StaffNode* current = staffHead;

        while (current != nullptr) {
            if (current->data.getStaffID() == id) {
                return current->data.getPosition() == "Cashier" &&
                       current->data.getWorkingTime() == shift;
            }
            current = current->next;
        }

        return false;
    }

    // Display only cashiers assigned to the selected shift and let the user choose one.
    bool chooseCashierForShift(string shift, string& selectedID) {
        int count = 0;
        StaffNode* current = staffHead;

        cout << "\n===== Cashiers - " << shift << " shift =====\n";
        while (current != nullptr) {
            if (current->data.getPosition() == "Cashier" &&
                current->data.getWorkingTime() == shift) {
                cout << ++count << ". " << current->data.getStaffID()
                     << " | " << current->data.getStaffName() << "\n";
            }
            current = current->next;
        }

        if (count == 0) {
            cout << "No cashiers are assigned to the " << shift << " shift.\n";
            return false;
        }

        int choice;
        cout << "Choose cashier (1-" << count << "): ";
        if (!(cin >> choice) || choice < 1 || choice > count) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid cashier selection.\n";
            return false;
        }

        count = 0;
        current = staffHead;
        while (current != nullptr) {
            if (current->data.getPosition() == "Cashier" &&
                current->data.getWorkingTime() == shift) {
                ++count;
                if (count == choice) {
                    selectedID = current->data.getStaffID();
                    cout << "Selected cashier: " << current->data.getStaffName()
                         << " (" << selectedID << ")\n";
                    return true;
                }
            }
            current = current->next;
        }
        return false;
    }

    // Display the menu and let the user select a drink instead of typing its ID.
    bool chooseMenuItem(string& selectedID, char& selectedSize) {
        if (menuHead == nullptr) {
            cout << "Menu is empty. No drink can be selected.\n";
            return false;
        }

        int count = 0;
        MenuNode* current = menuHead;
        cout << "\n===== Select a Drink =====\n";
        while (current != nullptr) {
            cout << ++count << ". ";
            current->data.displayMenu();
            current = current->next;
        }

        int choice;
        cout << "Choose drink (1-" << count << "): ";
        if (!(cin >> choice) || choice < 1 || choice > count) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid drink selection.\n";
            return false;
        }

        current = menuHead;
        for (int i = 1; i < choice; ++i) current = current->next;
        selectedID = current->data.getDrinkID();
        selectedSize = current->data.getSize();
        cout << "Selected: " << current->data.getDrinkName()
             << " (" << selectedID << ", size " << selectedSize << ")\n";
        return true;
    }

    // Display the fixed inventory ingredients and return the selected item name.
    bool chooseInventoryItem(string& selectedItem) {
        const string items[] = {"coffee", "tea", "matcha", "honey", "sugar", "milk", "lemon"};
        cout << "\n===== Select Inventory Item =====\n";
        for (int i = 0; i < 7; ++i) {
            cout << (i + 1) << ". " << items[i] << " (Stock: "
                 << inventory.getStock(items[i]) << ")\n";
        }

        int choice;
        cout << "Choose item (1-7): ";
        if (!(cin >> choice) || choice < 1 || choice > 7) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid inventory selection.\n";
            return false;
        }
        selectedItem = items[choice - 1];
        return true;
    }
    int getStaffNumberFromID(string id) {
        if (id.size() < 2 || id[0] != 'S') return 0;
        for (int i = 1; i < (int)id.size(); i++)
            if (id[i] < '0' || id[i] > '9') return 0;
        try { return stoi(id.substr(1)); }
        catch (...) { return 0; }
    }

    // Administrator password.
    string adminPassword;

    // Ask for the password whenever an administrator function is used.
    bool checkAdminPassword() {
        string enteredPassword;

        cout << "Enter administrator password: ";
        cin >> enteredPassword;
        cin.ignore(10000, '\n');

        if (enteredPassword == adminPassword) {
            return true;
        }

        cout << "Incorrect password. Access denied.\n";
        return false;
    }

public:
    CoffeeShop() {
        menuHead = nullptr;
        staffHead = nullptr;
        staffTail = nullptr;
        orderHead = nullptr;
        orderTail = nullptr;
        nextOrderID = 1;
        nextStaffNumber = 1;

        // Default administrator password.
        adminPassword = "neaksr";
        //ADD
        loadMenuFromCSV();
        loadStaffFromCSV();
        inventory.loadInventoryFromCSV();
        loadOrdersCSV();
        loadOrderItemsCSV();
    }

    // ---------- ADMINISTRATOR SECURITY ----------

    void accessMenuManagement() {
        if(checkAdminPassword()) {
            cout << "\nWelcome to Menu Management, Administrator!\n";
            menuManagement();
        } else {
            cout << "Access Denied!\n";
        }
    }

    void accessInventoryManagement() {
        if(checkAdminPassword()) {
            cout << "\nWelcome to Inventory Management, Administrator!\n";
            manageInventory();
        } else {
            cout << "Access Denied!\n";
        }
    }

    void accessStaffManagement() {
        if(checkAdminPassword()) {
            cout << "\nWelcome to Staff Management, Administrator!\n";
            staffMenu();
        } else {
            cout << "Access Denied!\n";
        }
    }

    void checkOrderHistory() {
        if(checkAdminPassword()) {
            viewOrderHistory();
        } else {
            cout << "Access Denied!\n";
        }
    }

    void GenerateSalesReport() {
        if(checkAdminPassword()) {
            generateSalesReport();
        } else {
            cout << "Access Denied!";
        }
    }

    void changeAdminPassword() {
        // The current password must be correct before changing it.
        if (checkAdminPassword() == false) {
            return;
        }

        string newPassword;

        cout << "Enter new password: ";
        cin >> newPassword;

        adminPassword = newPassword;
        cout << "Administrator password changed successfully.\n";
    }

    // Free all nodes when the CoffeeShop object is destroyed.
    ~CoffeeShop() {
        MenuNode* menuCurrent = menuHead;
        while (menuCurrent != nullptr) {
            MenuNode* temp = menuCurrent;
            menuCurrent = menuCurrent->next;
            delete temp;
        }

        // Delete all nodes in the doubly linked staff list.
        StaffNode* staffCurrent = staffHead;
        while (staffCurrent != nullptr) {
            StaffNode* temp = staffCurrent;
            staffCurrent = staffCurrent->next;
            delete temp;
        }

        // Delete all nodes in the circular order list.
        if (orderHead != nullptr) {
            OrderNode* orderCurrent = orderHead;

            do {
                OrderNode* temp = orderCurrent;
                orderCurrent = orderCurrent->next;
                delete temp->data;
                delete temp;
            } while (orderCurrent != orderHead);
        }
    }

    // ---------- MENU LINKED LIST ----------

    void addMenuItem(Menu newMenu) {

        MenuNode* current = menuHead;

    // Check duplicate ID
    while (current != nullptr) {
        if (current->data.getDrinkID() == newMenu.getDrinkID()) {
            cout << "Drink ID already exists.\n";
            return;
        }

        current = current->next;
    }

        
        MenuNode* newNode = new MenuNode(newMenu);

        if (menuHead == nullptr) {
            menuHead = newNode;
        } else {
            MenuNode* current = menuHead;

            while (current->next != nullptr) {
                current = current->next;
            }

            current->next = newNode;
        }

        cout << "Menu item added.\n";
    }

    void viewMenu() {
        if (menuHead == nullptr) {
            cout << "Menu is empty.\n";
            return;
        }

        MenuNode* current = menuHead;

        while (current != nullptr) {
            current->data.displayMenu();
            current = current->next;
        }
    }

    void removeMenuItem(string id) {
        MenuNode* current = menuHead;
        MenuNode* previous = nullptr;

        while (current != nullptr) {
            if (current->data.getDrinkID() == id) {
                if (previous == nullptr) {
                    menuHead = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                cout << "Menu item removed.\n";
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Menu item not found.\n";
    }
    // Heang
    void searchMenuItem(string id){
        MenuNode *current = menuHead;
        while(current!=nullptr){
            if(current->data.getDrinkID()==id){
                current->data.displayMenu();
                return;
            }
            current = current->next;
        }
        cout << "The item not found." << endl;
    }

    // Retrieve the selling price from the menu using both drink ID and size.
    bool getMenuPrice(string id, char size, double& price) {
        MenuNode* current = menuHead;

        while (current != nullptr) {
            if (current->data.getDrinkID() == id &&
                current->data.getSize() == size) {
                price = current->data.getPrice();
                return true;
            }
            current = current->next;
        }

        return false;
    }
    void updateMenuItem(string id){
        MenuNode *current = menuHead;
        while(current!=nullptr){
            if(current->data.getDrinkID()==id){
                string name, type;
                char size;
                double price;
                cout << "Enter new drink name: ";
                getline(cin, name);
                cout << "Enter new drink size: ";
                cin>>size;
                cout << "Enter new drink price: ";
                while(!(cin>>price)||price<=0){
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Invalid Price. Enter again: ";
                }
                cin.ignore(10000, '\n');
                cout << "Enter new drink type: ";
                getline(cin, type);
                current->data.setDrinkName(name);
                current->data.setSize(size);
                current->data.setPrice(price);
                current->data.setType(type);
                cout << "Menu update successfull." << endl;
                return;
            }
            current = current->next;
        }
        cout << "Item not found." << endl;
    }

    void loadMenuFromCSV() {
    ifstream file("menu.csv");

    if (!file.is_open()) {
        cout << "Cannot open menu.csv\n";
        return;
    }

    string line;

    // Skip header
    getline(file, line);

    while (getline(file, line)) {

        if(line.empty()) {
            continue;
        }

        string id = "";
        string name = "";
        string sizeText = "";
        string priceText = "";
        string type = "";

        int column = 0;

        for (int i = 0; i < line.length(); i++) {
            if (line[i] == ',') {
                column++;
            }
            else {
                if (column == 0) id += line[i];
                else if (column == 1) name += line[i];
                else if (column == 2) sizeText += line[i];
                else if (column == 3) priceText += line[i];
                else if (column == 4) type += line[i];
            }
        }

        char menuSize = sizeText[0];
        double price = stod(priceText);

        Menu newMenu(id, name, menuSize, price, type);

        addMenuItem(newMenu);
    }

    file.close();

    cout << "Menu data loaded successfully.\n";
}

    void saveMenuToCSV() {
        ofstream file("menu.csv");

        if(!file.is_open()) {
            cout << "Can't open file.\n";
            return;
        }

        file << "drink_id,drink_name,size,price,type\n";

        MenuNode *current = menuHead;
        while(current != nullptr) {
            file << current->data.getDrinkID() << ","
                 << current->data.getDrinkName() << ","
                 << current->data.getSize() << ","
                 << current->data.getPrice() << ","
                 << current->data.getType() << "\n";

            current = current->next;
        }

        file.close();

        cout << "Menu data is saved successfully!" << endl;
    }

    void menuManagement() {
        int choice;

        do {
            cout << "\n===== MENU MANAGEMENT =====\n";
            cout << "1. Add Menu Item\n";
            cout << "2. View Menu\n";
            cout << "3. Search Menu Item\n";
            cout << "4. Update Menu Item\n";
            cout << "5. Remove Menu Item\n";
            cout << "0. Return to Main Menu\n";
            cout << "Choice: ";
            cin >> choice;
            cin.ignore(10000, '\n');

            switch (choice) {
                case 1: {
                    string id, name, type;
                    char size;
                    double price;
                    cout << "Enter drink ID: ";
                    getline(cin, id);
                    cout << "Enter drink name: ";
                    getline(cin, name);
                    cout << "Enter size (S/M/L): ";
                    cin >> size;
                    cout << "Enter price: ";
                    cin >> price;
                    cin.ignore(10000, '\n');
                    cout << "Enter type: ";
                    getline(cin, type);
                    addMenuItem(Menu(id, name, size, price, type));
                    saveMenuToCSV();
                    break;
                }
                case 2:
                    viewMenu();
                    break;
                case 3: {
                    string id;
                    char size;
                    if (chooseMenuItem(id, size)) searchMenuItem(id);
                    break;
                }
                case 4: {
                    string id;
                    char size;
                    if (chooseMenuItem(id, size)) {
                        updateMenuItem(id);
                        saveMenuToCSV();
                    }
                    break;
                }
                case 5: {
                    string id;
                    char size;
                    if (chooseMenuItem(id, size)) {
                        removeMenuItem(id);
                        saveMenuToCSV();
                    }
                    break;
                }
                case 0:
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }

    // ---------- INVENTORY ----------

    void manageInventory() {
        int choice;
        string item;
        int quantity;

    do {
        cout << "\n===== Inventory Management =====\n";
        cout << "1. Add stock\n";
        cout << "2. Set stock quantity\n";
        cout << "3. View inventory\n";
        cout << "0. Return to Main Menu\n";
        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: {
                if (!chooseInventoryItem(item)) break;
                cout << "Enter quantity to add: ";
                cin >> quantity;
                inventory.addInventory(item, quantity);
                // ADD
                inventory.saveInventoryToCSV();
                break;
            }
            case 2: {
                if (!chooseInventoryItem(item)) break;
                cout << "Enter new stock quantity: ";
                cin >> quantity;
                inventory.updateInventory(item, quantity);
                // ADD
                inventory.saveInventoryToCSV();
                break;
            }
            case 3: {
                inventory.viewInventory();
                break;
            }
            case 0: {
                cout << "Returning to main menu...\n";
                break;
            }
            default: {
                cout << "Invalid choice.\n";
            }
        }
    } while (choice != 0);

    }

    // ---------- STAFF LINKED LIST ----------

    void addStaff(Staff newStaff) {
        //FIX
        string expectedID = getExpectedStaffID();
        if (newStaff.getStaffID() != expectedID) {
            cout << "Error: Invalid Staff ID '" << newStaff.getStaffID()
                 << "'. Next Staff ID must be " << expectedID << ".\n";
            return;
        }

        StaffNode* newNode = new StaffNode(newStaff);

        if (staffHead == nullptr) {
            staffHead = newNode;
            staffTail = newNode;
        } else {
            staffTail->next = newNode;
            newNode->previous = staffTail;
            staffTail = newNode;
        }

        nextStaffNumber++;
        cout << "Staff member added.\n";
    }

    void viewStaff() {
        if (staffHead == nullptr) {
            cout << "There is no staff record.\n";
            return;
        }

        StaffNode* current = staffHead;

        while (current != nullptr) {
            current->data.displayStaff();
            current = current->next;
        }
    }


    // Display staff from the last node to the first node.
    void viewStaffReverse() {

        if (staffTail == nullptr) {
            cout << "There is no staff record.\n";
            return;
        }

        StaffNode* current = staffTail;

        while (current != nullptr) {
            current->data.displayStaff();
            current = current->previous;
        }
    }

    void removeStaff(string id) {

        StaffNode* current = staffHead;

        while (current != nullptr) {
            if (current->data.getStaffID() == id) {
                if (current == staffHead) {
                    staffHead = current->next;
                } else {
                    current->previous->next = current->next;
                }

                if (current == staffTail) {
                    staffTail = current->previous;
                } else {
                    current->next->previous = current->previous;
                }

                delete current;
                cout << "Staff member removed.\n";
                return;
            }

            current = current->next;
        }

        cout << "Staff member not found.\n";
    }
    // Heang
    void searchStaff(string id){
        StaffNode *current = staffHead;
        while(current!=nullptr){
            if(current->data.getStaffID()==id){
                current->data.displayStaff();
                return;
            }
            current = current->next;
        }
        cout << "Staff not found." << endl;
    }
    void updateStaff(string id){
        StaffNode *current = staffHead;
        while(current!=nullptr){
            if(current->data.getStaffID()==id){
                string name, position, time;
                cout << "Enter new name: ";
                getline(cin, name);
                cout << "Enter new position: ";
                getline(cin, position);
                cout << "Enter new working time: ";
                getline(cin, time);

                current->data.updateStaff(name, position, time);
                cout << "Staff update successfullly." << endl;
                return;
            }
            current = current->next;
        }
        cout << "Staff not found." << endl;
    }

    void loadStaffFromCSV() {
        ifstream file("staff.csv");

        if (!file.is_open()) {
            cout << "Cannot open staff.csv\n";
            return;
        }

        string line;

        // Skip header
        getline(file, line);

        while (getline(file, line)) {
            if (!line.empty() && line[line.size() - 1] == '\r') {
                line.erase(line.size() - 1);
            }

            if (line.empty()) {
                continue;
            }

            string id = "";
            string name = "";
            string position = "";
            string time = "";

            int column = 0;

            for (int i = 0; i < (int)line.length(); i++) {
                if (line[i] == ',') {
                    column++;
                } else {
                    if (column == 0) id += line[i];
                    else if (column == 1) name += line[i];
                    else if (column == 2) position += line[i];
                    else if (column == 3) time += line[i];
                }
            }

            Staff newStaff(id, name, position, time);
            StaffNode* newNode = new StaffNode(newStaff);

            if (staffHead == nullptr) {
                staffHead = newNode;
                staffTail = newNode;
            } else {
                staffTail->next = newNode;
                newNode->previous = staffTail;
                staffTail = newNode;
            }

            int staffNumber = getStaffNumberFromID(id);
            if (staffNumber >= nextStaffNumber)
                nextStaffNumber = staffNumber + 1;
        }

        file.close();
        cout << "Staff data loaded successfully.\n";
    }

    void saveStaffToCSV() {
        ofstream file("staff.csv");

        if (!file.is_open()) {
            cout << "Can't open staff.csv.\n";
            return;
        }

        file << "staff_id,staff_name,position,working_time\n";

        StaffNode* current = staffHead;
        while (current != nullptr) {
            file << current->data.getStaffID() << ","
                 << current->data.getStaffName() << ","
                 << current->data.getPosition() << ","
                 << current->data.getWorkingTime() << "\n";

            current = current->next;
        }

        file.close();
        cout << "Staff data is saved successfully!\n";
    }

    void staffMenu() {
    int choice;

    do {
        cout << "\n===== STAFF MANAGEMENT =====\n";
        cout << "1. Add Staff\n";
        cout << "2. View Staff\n";
        cout << "3. Search Staff\n";
        cout << "4. Update Staff\n";
        cout << "5. Delete Staff\n";
        cout << "6. View Staff in Reverse\n";
        cout << "0. Return to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:{
            // Heang
            string id, name, position, time;
            //FIX
            cout << "Enter new id (expected " << getExpectedStaffID() << "): ";
            getline(cin, id);
            cout << "Enter new name: ";
            getline(cin, name);
            cout << "Enter new position: ";
            getline(cin, position);
            cout << "Enter new working time: ";
            getline(cin, time);
            addStaff(Staff(id,name,position,time));
            saveStaffToCSV();
            break;
            }

            case 2:
                viewStaff();
                break;

            case 3:{
                // Add
                string id;
                cout << "Enter id to search: ";
                getline(cin, id);
                searchStaff(id);
                break;
            }
            case 4:{
                // Add
                string id;
                cout << "Enter id to update: ";
                getline(cin, id);
                updateStaff(id);
                saveStaffToCSV();
                break;
            }
            case 5:{
                // Add
                string id;
                cout << "Enter id to delete: ";
                getline(cin, id);
                removeStaff(id);
                saveStaffToCSV();
                break;
            }
            case 6:
                viewStaffReverse();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

    // ---------- ORDER LINKED LIST ----------

    void takeOrder(string date, string time, string staffID) {
        Order* newOrder = new Order(nextOrderID, date, time, staffID);
        nextOrderID++;

        OrderNode* newNode = new OrderNode(newOrder);

        if (orderHead == nullptr) {
            orderHead = newNode;
            orderTail = newNode;
            orderTail->next = orderHead;
        } else {
            orderTail->next = newNode;
            orderTail = newNode;
            orderTail->next = orderHead;
        }

        cout << "New order created. Order ID: "
             << newOrder->getOrderID() << endl;

    }

    void saveOrdersCSV()
    {

        ofstream file("orders.csv");

        if (!file.is_open())
        {
            cout << "Cannot open orders.csv\n";
            return;
        }

        file << "OrderID,Date,Time,StaffID,Status\n";

        OrderNode *current = orderHead;

        if (current != nullptr)
        {

            do
            {

                file << current->data->getOrderID() << ","
                     << current->data->getOrderDate() << ","
                     << current->data->getOrderTime() << ","
                     << current->data->getStaffID() << ","
                     << current->data->getStatus() << "\n";

                current = current->next;

            } while (current != orderHead);
        }

        file.close();

        cout << "Orders saved successfully!\n";
    }


    void loadOrdersCSV() {
        ifstream file("orders.csv");
        if (!file.is_open()) {
            cout << "No orders.csv found. Starting with empty order history.\n";
            return;
        }
        string line;
        getline(file, line);
        while (getline(file, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            string f[5];
            int col = 0;
            for (char ch : line) {
                if (ch == ',') ++col;
                else if (col < 5) f[col] += ch;
            }
            if (col != 4) {
                cout << "Skipped invalid order record: " << line << endl;
                continue;
            }
            try {
                int id = stoi(f[0]);
                if (id <= 0 || f[1].empty() || f[2].empty() || f[3].empty()) continue;
                Order* order = new Order(id, f[1], f[2], f[3]);
                order->setStatusFromCSV(f[4]);
                OrderNode* node = new OrderNode(order);
                if (orderHead == nullptr) {
                    orderHead = orderTail = node;
                    orderTail->next = orderHead;
                } else {
                    orderTail->next = node;
                    orderTail = node;
                    orderTail->next = orderHead;
                }
                if (id >= nextOrderID) nextOrderID = id + 1;
            } catch (...) {
                cout << "Skipped invalid order record: " << line << endl;
            }
        }
        file.close();
        cout << "Orders loaded from orders.csv\n";
    }

    void saveOrderItemsCSV() {
        ofstream file("order_items.csv");
        if (!file.is_open()) {
            cout << "Cannot save order_items.csv\n";
            return;
        }
        file << "OrderID,DrinkID,Size,Quantity,UnitPrice\n";
        if (orderHead != nullptr) {
            OrderNode* current = orderHead;
            do {
                current->data->saveItemsToCSV(file);
                current = current->next;
            } while (current != orderHead);
        }
        file.close();
    }

    void loadOrderItemsCSV() {
        ifstream file("order_items.csv");
        if (!file.is_open()) {
            cout << "No order_items.csv found. Orders will start without saved items.\n";
            return;
        }
        string line;
        getline(file, line);
        while (getline(file, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            string f[5];
            int col = 0;
            for (char ch : line) {
                if (ch == ',') ++col;
                else if (col < 5) f[col] += ch;
            }
            if (col != 4 || f[2].empty()) continue;
            try {
                int orderID = stoi(f[0]);
                int quantity = stoi(f[3]);
                double price = stod(f[4]);
                Order* order = findOrder(orderID);
                if (order == nullptr) {
                    cout << "Skipped item for unknown order: " << orderID << endl;
                    continue;
                }
                order->loadItemFromCSV(f[1], f[2][0], quantity, price);
            } catch (...) {
                cout << "Skipped invalid order item record: " << line << endl;
            }
        }
        file.close();
        cout << "Order items loaded from order_items.csv\n";
    }

    void saveAllOrderData() {
        saveOrdersCSV();
        saveOrderItemsCSV();
    }

    void viewOrderHistory() {
        if (orderHead == nullptr) {
            cout << "There is no order history.\n";
            return;
        }

        OrderNode* current = orderHead;

        do {
            current->data->displayOrder();
            current = current->next;
        } while (current != orderHead);
    }

    // Display only the latest active order, not the complete order history.
    // Pending and Confirmed orders are considered active.
    void viewCurrentOrder() {
        if (orderHead == nullptr) {
            cout << "No current order. Please create a new order first.\n";
            return;
        }

        OrderNode* current = orderHead;
        Order* latestActiveOrder = nullptr;

        do {
            string status = current->data->getStatus();

            if (status == "Pending" || status == "Confirmed") {
                latestActiveOrder = current->data;
            }

            current = current->next;
        } while (current != orderHead);

        if (latestActiveOrder == nullptr) {
            cout << "No current order. Please create a new order first.\n";
            return;
        }

        latestActiveOrder->displayOrder();
    }

    Order* findOrder(int id) {
        if (orderHead == nullptr) return nullptr;

        OrderNode* current = orderHead;
        do {
            if (current->data->getOrderID() == id) {
                return current->data;
            }
            current = current->next;
        } while (current != orderHead);

        return nullptr;
    }

    void searchOrderByID(int id) {
        Order* foundOrder = findOrder(id);
        if (foundOrder == nullptr) {
            cout << "Order not found.\n";
        } else {
            foundOrder->displayOrder();
        }
    }

    void addItemToOrder(int id, string drinkID, char size, int quantity) {
        Order* order = findOrder(id);
        if (order == nullptr) {
            cout << "Order not found.\n";
            return;
        }

        if (quantity <= 0) {
            cout << "Quantity must be greater than zero.\n";
            return;
        }

        double price = 0;
        if (!getMenuPrice(drinkID, size, price)) {
            cout << "Menu item not found for that drink ID and size.\n";
            return;
        }

        if (price <= 0) {
            cout << "The menu price is invalid. Please update the menu first.\n";
            return;
        }

        cout << "Retrieved unit price: $" << price << endl;
        order->addItem(drinkID, size, quantity, price);
        saveAllOrderData();
    }

    void updateItemInOrder(int id, string drinkID, char size, int quantity) {
        Order* order = findOrder(id);
        if (order == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        order->updateItem(drinkID, size, quantity);
        saveAllOrderData();
    }

    void removeItemFromOrder(int id, string drinkID, char size) {
        Order* order = findOrder(id);
        if (order == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        order->removeItem(drinkID, size);
        saveAllOrderData();
    }

    void confirmOrderByID(int id) {
        Order* foundOrder = findOrder(id);
        if (foundOrder == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        foundOrder->confirmOrder();
        saveAllOrderData();
    }

    void cancelOrderByID(int id) {
        Order* foundOrder = findOrder(id);
        if (foundOrder == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        foundOrder->cancelOrder();
        saveAllOrderData();
    }

    void completeOrderByID(int id) {
        Order* foundOrder = findOrder(id);
        if (foundOrder == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        foundOrder->completeOrder();
        saveAllOrderData();
        saveDailySalesToCSV();
    }

    void orderManagement() {
        int choice;

        do {
            cout << "\n===== ORDER MANAGEMENT =====\n";
            cout << "1. Create New Order\n";
            cout << "2. Search Order\n";
            cout << "3. Update Order Item\n";
            cout << "4. Remove Order Item\n";
            cout << "5. View Current Order\n";
            cout << "6. Confirm Order\n";
            cout << "7. Cancel Order\n";
            cout << "8. Complete Order\n";
            //Fix
            cout << "9. Add Item to order\n";
            cout << "10. Return to Main Menu\n";
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    string date, time, staffID;
                    cout << "Enter date: ";
                    cin >> date;
                    cout << "Enter working shift (morning/afternoon/evening): ";
                    cin >> time;

                    if (!isValidShift(time)) {
                        cout << "Invalid shift. Choose morning, afternoon, or evening. Order not created.\n";
                        break;
                    }

                    if (!chooseCashierForShift(time, staffID)) {
                        cout << "Order not created because no valid cashier was selected.\n";
                        break;
                    }

                    takeOrder(date, time, staffID);
                    int newID = orderTail->data->getOrderID();

                    char add;
                    cout << "Add items now? (y/n): ";
                    cin >> add;

                    while (add == 'y' || add == 'Y') {
                        string drinkID;
                        char size;
                        int qty;

                        if (!chooseMenuItem(drinkID, size)) break;
                        cout << "Quantity: ";
                        cin >> qty;

                        addItemToOrder(newID, drinkID, size, qty);

                        cout << "Add another item? (y/n): ";
                        cin >> add;
                    }
                    break;
                }

                case 2: {
                    int id;
                    cout << "Enter order ID: ";
                    cin >> id;
                    searchOrderByID(id);
                    break;
                }

                case 3: {
                    int id;
                    string drinkID;
                    char size;
                    int quantity;
                    cout << "Enter order ID: ";
                    cin >> id;
                    if (!chooseMenuItem(drinkID, size)) break;
                    cout << "Enter new drink quantity: ";
                    cin >> quantity;
                    updateItemInOrder(id, drinkID, size, quantity);
                    break;
                }

                case 4: {
                    int id;
                    string drinkID;
                    char size;
                    cout << "Enter order ID: ";
                    cin >> id;
                    if (!chooseMenuItem(drinkID, size)) break;
                    removeItemFromOrder(id, drinkID, size);
                    break;
                }

                case 5:
                    viewCurrentOrder();
                    break;

                case 6: {
                    int id;
                    cout << "Enter order ID: ";
                    cin >> id;
                    confirmOrderByID(id);
                    break;
                }

                case 7: {
                    int id;
                    cout << "Enter order ID: ";
                    cin >> id;
                    cancelOrderByID(id);
                    break;
                }

                case 8: {
                    int id;
                    cout << "Enter order ID: ";
                    cin >> id;
                    completeOrderByID(id);
                    break;
                }
                case 9:{
                    int id, qty;
                    string drinkID;
                    char size;
                    cout << "Enter order ID: ";
                    cin >> id;
                    if (!chooseMenuItem(drinkID, size)) break;
                    cout << "Quantity: ";
                    cin >> qty;
                    addItemToOrder(id, drinkID, size, qty);
                    break;
                }
                case 10:
                    cout << "Returning to Main Menu...\n";
                    break;

                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 10);
        saveAllOrderData();
    }



    // ---------- MAIN PROGRAM MENU ----------  HEANG

    void saveDailySalesToCSV(){
        ofstream file("daily_sales.csv");
        if(!file.is_open()){
            cout << "Cannot save daily_sales.csv" << endl;
            return;
        }

        file << "Date,Completed_Orders,Total_Revenue" << endl;

        if(orderHead==nullptr){
            return;
        }
        OrderNode *current = orderHead;
        do{
            Order *order = current->data;
            if(order->getStatus()=="Completed"){
                string date = order->getOrderDate();

                bool alreadyDone = false;
                OrderNode *earlier = orderHead;
                while(earlier!=current){
                    if(earlier->data->getStatus()=="Completed"&&earlier->data->getOrderDate()==date){
                        alreadyDone = true;
                        break;
                    }
                    earlier = earlier->next;
                }
                if(!alreadyDone){
                    int count = 0;
                    double revenue = 0;
                    OrderNode *check = orderHead;
                    do{
                        if(check->data->getStatus()=="Completed"&&check->data->getOrderDate()==date){
                            count++;
                            revenue += check->data->calculateTotal();
                        }
                        check = check->next;
                    } while (check != orderHead);
                    file << date << "," << count << "," << revenue << "\n";
                }
            }
            current = current->next;
        } while (current != orderHead);
    }
    void generateSalesReport() {
        SalesReport report;
        report.calculateReport(orderHead);
        report.displayReport();
        saveDailySalesToCSV();
    }

    // ---------- MAIN PROGRAM MENU ----------

    void displayMainMenu() {
        cout << "\n========== COFFEE SHOP SYSTEM ==========\n";
        cout << "1. Manage Menu (Administrator)\n";
        cout << "2. Manage Inventory (Administrator)\n";
        cout << "3. Manage Order\n";
        cout << "4. View Order History (Administrator)\n";
        cout << "5. Manage Staff (Administrator)\n";
        cout << "6. Sales Report (Administrator)\n";
        cout << "7. Change Administrator Password\n";
        cout << "8. Exit\n";
        cout << "========================================\n";
    }

    // CSV loading and saving will be designed in a later phase.
};

int main() {
    CoffeeShop shop;
    int choice;

    do {
        shop.displayMainMenu();
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                shop.accessMenuManagement();
                break;
            case 2:
                shop.accessInventoryManagement();
                break;
            case 3:
                shop.orderManagement();
                break;
            case 4:
                shop.checkOrderHistory();
                break;
            case 5:
                shop.accessStaffManagement();
                break;
            case 6:
                shop.GenerateSalesReport();
                break;
            case 7:
                shop.changeAdminPassword();
                break;
            case 8:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 8);


    return 0;
}
