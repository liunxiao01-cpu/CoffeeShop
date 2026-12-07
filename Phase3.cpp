#include <iostream>
#include <string>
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
    int nextOrderStaffNumber;

    string getExpectedStaffID() const {
        return "S" + to_string(nextStaffNumber);
    }

    string getExpectedOrderStaffID() const {
        return "S" + to_string(nextOrderStaffNumber);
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
        nextOrderStaffNumber = 1;

        // Default administrator password.
        adminPassword = "neaksr";
    }

    // ---------- ADMINISTRATOR SECURITY ----------

    void accessMenuManagement() {
        if(checkAdminPassword()) {
            menuManagement();
        } else {
            cout << "Access Denied!\n";
        }
    }

    void accessInventoryManagement() {
        if(checkAdminPassword()) {
            manageInventory();
        } else {
            cout << "Access Denied!\n";
        }
    }

    void accessStaffManagement() {
        if(checkAdminPassword()) {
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
        if (checkAdminPassword() == false) return;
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
    void updateMenuItem(string id){
        if(checkAdminPassword()==false){
            cout << "Cannot update." << endl;
            return;
        }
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
                    break;
                }
                case 2:
                    viewMenu();
                    break;
                case 3: {
                    string id;
                    cout << "Enter drink ID: ";
                    getline(cin, id);
                    searchMenuItem(id);
                    break;
                }
                case 4: {
                    string id;
                    cout << "Enter drink ID: ";
                    getline(cin, id);
                    updateMenuItem(id);
                    break;
                }
                case 5: {
                    string id;
                    cout << "Enter drink ID: ";
                    getline(cin, id);
                    removeMenuItem(id);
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
        if (checkAdminPassword() == false) return;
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
                cout << "Enter item name: ";
                cin >> item;
                cout << "Enter quantity: ";
                cin >> quantity;
                inventory.addInventory(item, quantity);
                break;
            }
            case 2: {
                cout << "Enter item name: ";
                cin >> item;
                cout << "Enter quantity: ";
                cin >> quantity;
                inventory.updateInventory(item, quantity);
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
        if (checkAdminPassword() == false) return;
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
        if (checkAdminPassword() == false) return;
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
        if (checkAdminPassword() == false) return;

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
        if (checkAdminPassword() == false) return;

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
        if(checkAdminPassword()==false){
            cout << "Incorrect password." << endl;
            return;
        }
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
        if(checkAdminPassword()==false){
            cout << "Incorrect password." << endl;
            return;
        }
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
                break;
            }
            case 5:{
                // Add
                string id;
                cout << "Enter id to delete: ";
                getline(cin, id);
                removeStaff(id);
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

    // Find the exact menu entry by drink ID and size.
    // The returned Menu object is the source of truth for the unit price.
    Menu* findMenuItem(string drinkID, char size) {
        MenuNode* current = menuHead;

        while (current != nullptr) {
            if (current->data.getDrinkID() == drinkID &&
                current->data.getSize() == size) {
                return &(current->data);
            }
            current = current->next;
        }

        return nullptr;
    }

    // Add an order item using the price stored in the Menu class.
    // The cashier never enters the unit price manually.
    void addMenuItemToOrder(int orderID, string drinkID, char size, int quantity) {
        Menu* menuItem = findMenuItem(drinkID, size);

        if (menuItem == nullptr) {
            cout << "Menu item with that ID and size was not found.\\n";
            return;
        }

        double unitPrice = menuItem->getPrice();

        if (unitPrice <= 0) {
            cout << "The menu item has an invalid price. Please update the menu first.\\n";
            return;
        }

        cout << "Unit price from menu: $" << unitPrice << endl;
        addItemToOrder(orderID, drinkID, size, quantity, unitPrice);
    }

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

    void viewOrderHistory() {
        if (checkAdminPassword() == false) return;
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

    void addItemToOrder(int id, string drinkID, char size, int quantity, double price) {
        Order* order = findOrder(id);
        if (order == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        order->addItem(drinkID, size, quantity, price);
    }

    void updateItemInOrder(int id, string drinkID, char size, int quantity) {
        Order* order = findOrder(id);
        if (order == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        order->updateItem(drinkID, size, quantity);
    }

    void removeItemFromOrder(int id, string drinkID, char size) {
        Order* order = findOrder(id);
        if (order == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        order->removeItem(drinkID, size);
    }

    void confirmOrderByID(int id) {
        Order* foundOrder = findOrder(id);
        if (foundOrder == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        foundOrder->confirmOrder();
    }

    void cancelOrderByID(int id) {
        Order* foundOrder = findOrder(id);
        if (foundOrder == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        foundOrder->cancelOrder();
    }

    void completeOrderByID(int id) {
        Order* foundOrder = findOrder(id);
        if (foundOrder == nullptr) {
            cout << "Order not found.\n";
            return;
        }
        foundOrder->completeOrder();
    }

    void orderManagement() {
        int choice;

        do {
            cout << "\n===== ORDER MANAGEMENT =====\n";
            cout << "1. Create New Order\n";
            cout << "2. Search Order\n";
            cout << "3. Update Order Item\n";
            cout << "4. Remove Order Item\n";
            cout << "5. View Order History\n";
            cout << "6. Confirm Order\n";
            cout << "7. Cancel Order\n";
            cout << "8. Complete Order\n";
            //Fix
            cout << "9.Add Item to order\n";
            cout << "10. Return to Main Menu\n";
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    string date, time, staffID;
                    cout << "Enter date: ";
                    cin >> date;
                    cout << "Enter time: ";
                    cin >> time;
                    //FIX
                    cout << "Enter staff ID (expected " << getExpectedOrderStaffID() << "): ";
                    cin >> staffID;

                    string expectedOrderStaff = getExpectedOrderStaffID();
                    if (staffID != expectedOrderStaff) {
                        cout << "Error: Invalid staff ID '" << staffID
                             << "'. Next staff ID must be " << expectedOrderStaff
                             << ". Order not created.\n";
                        break;
                    }

                    takeOrder(date, time, staffID);
                    nextOrderStaffNumber++;
                    int newID = orderTail->data->getOrderID();

                    char add;
                    cout << "Add items now? (y/n): ";
                    cin >> add;

                    while (add == 'y' || add == 'Y') {
                        string drinkID;
                        char size;
                        int qty;

                        cout << "Drink ID: ";
                        cin >> drinkID;
                        cout << "Size (S/M/L): ";
                        cin >> size;
                        cout << "Quantity: ";
                        cin >> qty;

                        addMenuItemToOrder(newID, drinkID, size, qty);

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
                    cout << "Enter drink ID: ";
                    cin >> drinkID;
                    cout << "Enter drink size: ";
                    cin >> size;
                    cout << "Enter drink quantity: ";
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
                    cout << "Enter drink ID: ";
                    cin >> drinkID;
                    cout << "Enter drink size: ";
                    cin >> size;
                    removeItemFromOrder(id, drinkID, size);
                    break;
                }

                case 5:
                    viewOrderHistory();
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
                    cout << "Drink ID: ";
                    cin >> drinkID;
                    cout << "Size (S/M/L): ";
                    cin >> size;
                    cout << "Quantity: ";
                    cin >> qty;
                    addMenuItemToOrder(id, drinkID, size, qty);
                    break;
                }
                case 10:
                    cout << "Returning to Main Menu...\n";
                    break;

                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 10);
    }

    void generateSalesReport() {
        SalesReport report;
        report.calculateReport(orderHead);
        report.displayReport();
    }

    // ---------- MAIN PROGRAM MENU ----------

    void displayMainMenu() {
        cout << "\n========== COFFEE SHOP SYSTEM ==========\n";
        cout << "1. Manage Menu (Administrator)\n";
        cout << "2. Manage Inventory (Administrator)\n";
        cout << "3. Take New Order\n";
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
                shop.viewOrderHistory();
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
