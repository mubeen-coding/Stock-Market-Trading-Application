#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// ==================== ACCOUNT & WALLET MANAGEMENT ====================

// Account class (OOP)
class Account {
public:
    int userId;
    string name;
    double balance;
    
    Account() {
        userId = 0;
        name = "";
        balance = 0.0;
    }
    
    Account(int id, string n, double bal) {
        userId = id;
        name = n;
        balance = bal;
    }

    void deposit(double amount){   //deposit function
        if(amount>0){
            balance += amount;
            cout<<"deposit succesfully"<<endl;

        }else {
            cout<<"insufficent balance"<<endl;
            return;

        }
    }

    void withdraw(double amount){   //withdraw function 
        if(amount>balance){
            cout<<"insufficent balance"<<endl;
            return;

        }else{
            balance -= amount;
            cout<<"successfull withdraw"<<endl;

        }
    }
    

    void display() {
        cout << "User ID: " << userId << " | Name: " << name 
             << " | Balance: $" << balance << endl;
    }
};

// Linked List Node
class AccountNode {
public:
    Account data;
    AccountNode* next;
    
    AccountNode(Account acc) {
        data = acc;
        next = NULL;
    }
};

// Linked List for multiple accounts
class AccountList {
public:
    AccountNode* head;
    
    AccountList() {
        head = NULL;
    }
    
    void addAccount(Account acc) {
        AccountNode* newNode = new AccountNode(acc);
        if (head == NULL) {
            head = newNode;
        } else {
            AccountNode* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    
    Account* findAccount(int userId) {
        AccountNode* temp = head;
        while (temp != NULL) {
            if (temp->data.userId == userId) {
                return &(temp->data);
            }
            temp = temp->next;
        }
        return NULL;
    }
    
    void displayAll() {
        if (head == NULL) {
            cout << "No accounts!" << endl;
            return;
        }
        AccountNode* temp = head;
        cout << "\n--- All Accounts ---" << endl;
        while (temp != NULL) {
            temp->data.display();
            temp = temp->next;
        }
    }
};

// Queue for deposit requests (Array-based)
class DepositQueue {
public:
    int userIds[50];
    double amounts[50];
    int front, rear, count;
    
    DepositQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }
    
    bool enqueue(int userId, double amount) {
        if (count >= 50) return false;
        rear = (rear + 1) % 50;
        userIds[rear] = userId;
        amounts[rear] = amount;
        count++;
        return true;
    }
    
    bool dequeue(int &userId, double &amount) {
        if (count == 0) return false;
        userId = userIds[front];
        amount = amounts[front];
        front = (front + 1) % 50;
        count--;
        return true;
    }
    
    void display() {
        if (count == 0) {
            cout << "No pending deposits!" << endl;
            return;
        }
        cout << "\n--- Pending Deposits ---" << endl;
        int idx = front;
        for (int i = 0; i < count; i++) {
            cout << "User: " << userIds[idx] << " | Amount: $" << amounts[idx] << endl;
            idx = (idx + 1) % 50;
        }
    }
};

// Stack for undo operations (Array-based)
class UndoStack {
public:
    string operations[30];
    double amounts[30];
    int top;
    
    UndoStack() {
        top = -1;
    }
    
    bool push(string op, double amount) {
        if (top >= 29) return false;
        top++;
        operations[top] = op;
        amounts[top] = amount;
        return true;
    }
    
    bool pop(string &op, double &amount) {
        if (top == -1) return false;
        op = operations[top];
        amount = amounts[top];
        top--;
        return true;
    }
    
    void display() {
        if (top == -1) {
            cout << "No undo history!" << endl;
            return;
        }
        cout << "\n--- Undo History ---" << endl;
        for (int i = top; i >= 0; i--) {
            cout << operations[i] << " | Amount: $" << amounts[i] << endl;
        }
    }
};

// Binary Tree Node
class UserTreeNode {
public:
    Account data;
    UserTreeNode* left;
    UserTreeNode* right;
    
    UserTreeNode(Account acc) {
        data = acc;
        left = NULL;
        right = NULL;
    }
};

// Binary Search Tree for fast user search
class UserBST {
public:
    UserTreeNode* root;
    
    UserBST() {
        root = NULL;
    }
    
    void insert(Account acc) {
        root = insertHelper(root, acc);
    }
    
    UserTreeNode* insertHelper(UserTreeNode* node, Account acc) {
        if (node == NULL) {
            return new UserTreeNode(acc);
        }
        if (acc.userId < node->data.userId) {
            node->left = insertHelper(node->left, acc);
        } else {
            node->right = insertHelper(node->right, acc);
        }
        return node;
    }
    
    Account* search(int userId) {
        UserTreeNode* result = searchHelper(root, userId);
        if (result != NULL) {
            return &(result->data);
        }
        return NULL;
    }
    
    UserTreeNode* searchHelper(UserTreeNode* node, int userId) {
        if (node == NULL || node->data.userId == userId) {
            return node;
        }
        if (userId < node->data.userId) {
            return searchHelper(node->left, userId);
        }
        return searchHelper(node->right, userId);
    }
};

// ==================== STOCK TRADING SYSTEM ====================

// Stock class (OOP)
class Stock {
public:
    string symbol;
    string name;
    double price;
    int shares;
    
    Stock() {
        symbol = "";
        name = "";
        price = 0.0;
        shares = 0;
    }
    
    Stock(string sym, string n, double p, int s) {
        symbol = sym;
        name = n;
        price = p;
        shares = s;
    }
    
    void display() {
        cout << symbol << " | " << name << " | Price: $" << price 
             << " | Available: " << shares << endl;
    }
};

// Linked List for stocks
class StockNode {
public:
    Stock data;
    StockNode* next;
    
    StockNode(Stock s) {
        data = s;
        next = NULL;
    }
};

class StockList {
public:
    StockNode* head;
    
    StockList() {
        head = NULL;
    }
    
    void addStock(Stock s) {
        StockNode* newNode = new StockNode(s);
        if (head == NULL) {
            head = newNode;
        } else {
            StockNode* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    
    Stock* findStock(string symbol) {
        StockNode* temp = head;
        while (temp != NULL) {
            if (temp->data.symbol == symbol) {
                return &(temp->data);
            }
            temp = temp->next;
        }
        return NULL;
    }
    
    void displayAll() {
        if (head == NULL) {
            cout << "No stocks!" << endl;
            return;
        }
        cout << "\n--- Available Stocks ---" << endl;
        StockNode* temp = head;
        int i = 1;
        while (temp != NULL) {
            cout << i++ << ". ";
            temp->data.display();
            temp = temp->next;
        }
    }
};

// Order Queue (Array-based)
class OrderQueue {
public:
    string types[50];
    string symbols[50];
    int quantities[50];
    int front, rear, count;
    
    OrderQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }
    
    bool enqueue(string type, string symbol, int qty) {
        if (count >= 50) return false;
        rear = (rear + 1) % 50;
        types[rear] = type;
        symbols[rear] = symbol;
        quantities[rear] = qty;
        count++;
        return true;
    }
    
    bool dequeue(string &type, string &symbol, int &qty) {
        if (count == 0) return false;
        type = types[front];
        symbol = symbols[front];
        qty = quantities[front];
        front = (front + 1) % 50;
        count--;
        return true;
    }
    
    void display() {
        if (count == 0) {
            cout << "No pending orders!" << endl;
            return;
        }
        cout << "\n--- Pending Orders ---" << endl;
        int idx = front;
        for (int i = 0; i < count; i++) {
            cout << types[idx] << " " << symbols[idx] 
                 << " | Qty: " << quantities[idx] << endl;
            idx = (idx + 1) % 50;
        }
    }
};

// Trade Stack (Array-based)
class TradeStack {
public:
    string actions[30];
    string symbols[30];
    int quantities[30];
    int top;
    
    TradeStack() {
        top = -1;
    }
    
    bool push(string action, string symbol, int qty) {
        if (top >= 29) return false;
        top++;
        actions[top] = action;
        symbols[top] = symbol;
        quantities[top] = qty;
        return true;
    }
    
    bool pop(string &action, string &symbol, int &qty) {
        if (top == -1) return false;
        action = actions[top];
        symbol = symbols[top];
        qty = quantities[top];
        top--;
        return true;
    }
    
    void display() {
        if (top == -1) {
            cout << "No trade history!" << endl;
            return;
        }
        cout << "\n--- Recent Trades ---" << endl;
        for (int i = top; i >= 0; i--) {
            cout << actions[i] << " " << symbols[i] 
                 << " | Qty: " << quantities[i] << endl;
        }
    }
};

// Stock Binary Tree
class StockTreeNode {
public:
    Stock data;
    StockTreeNode* left;
    StockTreeNode* right;
    
    StockTreeNode(Stock s) {
        data = s;
        left = NULL;
        right = NULL;
    }
};

class StockBST {
public:
    StockTreeNode* root;
    
    StockBST() {
        root = NULL;
    }
    
    void insert(Stock s) {
        root = insertHelper(root, s);
    }
    
    StockTreeNode* insertHelper(StockTreeNode* node, Stock s) {
        if (node == NULL) {
            return new StockTreeNode(s);
        }
        if (s.symbol < node->data.symbol) {
            node->left = insertHelper(node->left, s);
        } else {
            node->right = insertHelper(node->right, s);
        }
        return node;
    }
    
    Stock* search(string symbol) {
        StockTreeNode* result = searchHelper(root, symbol);
        if (result != NULL) {
            return &(result->data);
        }
        return NULL;
    }
    
    StockTreeNode* searchHelper(StockTreeNode* node, string symbol) {
        if (node == NULL || node->data.symbol == symbol) {
            return node;
        }
        if (symbol < node->data.symbol) {
            return searchHelper(node->left, symbol);
        }
        return searchHelper(node->right, symbol);
    }
};

// ==================== TRANSACTION & REPORTING ====================

// Transaction class (OOP)
class Transaction {
public:
    int txId;
    int userId;
    string type;
    string symbol;
    double amount;
    
    Transaction() {
        txId = 0;
        userId = 0;
        type = "";
        symbol = "";
        amount = 0.0;
    }
    
    Transaction(int id, int uid, string t, string sym, double amt) {
        txId = id;
        userId = uid;
        type = t;
        symbol = sym;
        amount = amt;
    }
    
    void display() {
        cout << "TX#" << txId << " | User: " << userId << " | " << type;
        if (symbol != "") cout << " " << symbol;
        cout << " | $" << amount << endl;
    }
};

// Transaction Linked List
class TransactionNode {
public:
    Transaction data;
    TransactionNode* next;
    
    TransactionNode(Transaction t) {
        data = t;
        next = NULL;
    }
};

class TransactionList {
public:
    TransactionNode* head;
    
    TransactionList() {
        head = NULL;
    }
    
    void addTransaction(Transaction t) {
        TransactionNode* newNode = new TransactionNode(t);
        if (head == NULL) {
            head = newNode;
        } else {
            TransactionNode* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    
    void displayAll() {
        if (head == NULL) {
            cout << "No transactions!" << endl;
            return;
        }
        cout << "\n--- All Transactions ---" << endl;
        TransactionNode* temp = head;
        while (temp != NULL) {
            temp->data.display();
            temp = temp->next;
        }
    }
    
    void displayByUser(int userId) {
        if (head == NULL) {
            cout << "No transactions!" << endl;
            return;
        }
        cout << "\n--- Transactions for User " << userId << " ---" << endl;
        TransactionNode* temp = head;
        bool found = false;
        while (temp != NULL) {
            if (temp->data.userId == userId) {
                temp->data.display();
                found = true;
            }
            temp = temp->next;
        }
        if (!found) {
            cout << "No transactions for this user!" << endl;
        }
    }
};

// Report Request Queue (Array-based)
class ReportQueue {
public:
    int userIds[30];
    string reportTypes[30];
    int front, rear, count;
    
    ReportQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }
    
    bool enqueue(int userId, string type) {
        if (count >= 30) return false;
        rear = (rear + 1) % 30;
        userIds[rear] = userId;
        reportTypes[rear] = type;
        count++;
        return true;
    }
    
    bool dequeue(int &userId, string &type) {
        if (count == 0) return false;
        userId = userIds[front];
        type = reportTypes[front];
        front = (front + 1) % 30;
        count--;
        return true;
    }
    
    void display() {
        if (count == 0) {
            cout << "No report requests!" << endl;
            return;
        }
        cout << "\n--- Report Requests ---" << endl;
        int idx = front;
        for (int i = 0; i < count; i++) {
            cout << "User: " << userIds[idx] << " | Type: " << reportTypes[idx] << endl;
            idx = (idx + 1) % 30;
        }
    }
};

// Recent Activity Stack (Array-based)
class ActivityStack {
public:
    string activities[20];
    double amounts[20];
    int top;
    
    ActivityStack() {
        top = -1;
    }
    
    bool push(string activity, double amount) {
        if (top >= 19) {
            // Shift down
            for (int i = 0; i < 19; i++) {
                activities[i] = activities[i + 1];
                amounts[i] = amounts[i + 1];
            }
            activities[19] = activity;
            amounts[19] = amount;
            return true;
        }
        top++;
        activities[top] = activity;
        amounts[top] = amount;
        return true;
    }
    
    void display() {
        if (top == -1) {
            cout << "No recent activity!" << endl;
            return;
        }
        cout << "\n--- Recent Activity ---" << endl;
        for (int i = top; i >= 0; i--) {
            cout << activities[i] << " | $" << amounts[i] << endl;
        }
    }
};

// Transaction Binary Tree
class TxTreeNode {
public:
    Transaction data;
    TxTreeNode* left;
    TxTreeNode* right;
    
    TxTreeNode(Transaction t) {
        data = t;
        left = NULL;
        right = NULL;
    }
};

class TransactionBST {
public:
    TxTreeNode* root;
    
    TransactionBST() {
        root = NULL;
    }
    
    void insert(Transaction t) {
        root = insertHelper(root, t);
    }
    
    TxTreeNode* insertHelper(TxTreeNode* node, Transaction t) {
        if (node == NULL) {
            return new TxTreeNode(t);
        }
        if (t.txId < node->data.txId) {
            node->left = insertHelper(node->left, t);
        } else {
            node->right = insertHelper(node->right, t);
        }
        return node;
    }
    
    Transaction* search(int txId) {
        TxTreeNode* result = searchHelper(root, txId);
        if (result != NULL) {
            return &(result->data);
        }
        return NULL;
    }
    
    TxTreeNode* searchHelper(TxTreeNode* node, int txId) {
        if (node == NULL || node->data.txId == txId) {
            return node;
        }
        if (txId < node->data.txId) {
            return searchHelper(node->left, txId);
        }
        return searchHelper(node->right, txId);
    }
};

// ==================== MAIN SYSTEM ====================

class TradingSystem {
public:
    // Account and wallet data structures
    AccountList accountList;
    UserBST userBST;
    DepositQueue depositQueue;
    UndoStack undoStack;
    
    // Stock trading data structures
    StockList stockList;
    StockBST stockBST;
    OrderQueue orderQueue;
    TradeStack tradeStack;
    
    // Transaction and reporting data structures
    TransactionList transactionList;
    TransactionBST transactionBST;
    ReportQueue reportQueue;
    ActivityStack activityStack;
    
    int nextUserId;
    int nextTxId;
    int currentUserId;
    
    TradingSystem() {
        nextUserId = 1001;
        nextTxId = 1;
        currentUserId = 0;
        
        // Add sample stocks
        Stock s1("AAPL", "Apple", 175.50, 1000);
        Stock s2("GOOGL", "Google", 140.25, 800);
        Stock s3("MSFT", "Microsoft", 380.75, 1200);
        
        stockList.addStock(s1);
        stockList.addStock(s2);
        stockList.addStock(s3);
        
        stockBST.insert(s1);
        stockBST.insert(s2);
        stockBST.insert(s3);
    }
    
    void createAccount() {
        string name;
        double initialDeposit;
        
        cout << "\n=== Create Account ===" << endl;
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Initial deposit: $";
        cin >> initialDeposit;
        
        Account newAcc(nextUserId, name, initialDeposit);
        accountList.addAccount(newAcc);
        userBST.insert(newAcc);
        
        if (initialDeposit > 0) {
            Transaction t(nextTxId++, nextUserId, "DEPOSIT", "", initialDeposit);
            transactionList.addTransaction(t);
            transactionBST.insert(t);
            activityStack.push("DEPOSIT by " + name, initialDeposit);
        }
        
        cout << "Account created! User ID: " << nextUserId << endl;
        nextUserId++;
    }
    
    void login() {
        int userId;
        cout << "\n=== Login ===" << endl;
        cout << "Enter User ID: ";
        cin >> userId;
        
        Account* acc = userBST.search(userId);
        if (acc == NULL) {
            cout << "User not found!" << endl;
            return;
        }
        
        currentUserId = userId;
        cout << "Welcome, " << acc->name << "!" << endl;
        acc->display();
    }
    
    void deposit() {
        if (currentUserId == 0) {
            cout << "Please login first!" << endl;
            return;
        }
        
        double amount;
        cout << "\n=== Deposit Money ===" << endl;
        cout << "Enter amount: $";
        cin >> amount;
        
        if (amount <= 0) {
            cout << "Invalid amount!" << endl;
            return;
        }
        
        depositQueue.enqueue(currentUserId, amount);
        cout << "Deposit queued. Processing..." << endl;
        
        // Process
        int uid;
        double amt;
        depositQueue.dequeue(uid, amt);
        
        Account* acc = userBST.search(uid);
        if (acc != NULL) {
            acc->balance += amt;
            undoStack.push("DEPOSIT", amt);
            
            Transaction t(nextTxId++, uid, "DEPOSIT", "", amt);
            transactionList.addTransaction(t);
            transactionBST.insert(t);
            activityStack.push("DEPOSIT", amt);
            
            cout << "Deposit successful! New balance: $" << acc->balance << endl;
        }
    }
    
    void buyStock() {
        if (currentUserId == 0) {
            cout << "Please login first!" << endl;
            return;
        }
        
        stockList.displayAll();
        
        string symbol;
        int qty;
        cout << "\n=== Buy Stock ===" << endl;
        cout << "Enter symbol: ";
        cin >> symbol;
        cout << "Enter quantity: ";
        cin >> qty;
        
        Stock* stock = stockBST.search(symbol);
        if (stock == NULL) {
            cout << "Stock not found!" << endl;
            return;
        }
        
        if (stock->shares < qty) {
            cout << "Not enough shares!" << endl;
            return;
        }
        
        double cost = stock->price * qty;
        Account* acc = userBST.search(currentUserId);
        
        if (acc->balance < cost) {
            cout << "Insufficient balance!" << endl;
            cout << "Need: $" << cost << " | Have: $" << acc->balance << endl;
            return;
        }
        
        orderQueue.enqueue("BUY", symbol, qty);
        cout << "Order placed. Processing..." << endl;
        
        // Process
        string type, sym;
        int quantity;
        orderQueue.dequeue(type, sym, quantity);
        
        acc->balance -= cost;
        stock->shares -= qty;
        tradeStack.push("BUY", symbol, qty);
        
        Transaction t(nextTxId++, currentUserId, "BUY", symbol, cost);
        transactionList.addTransaction(t);
        transactionBST.insert(t);
        activityStack.push("BUY " + symbol, cost);
        
        cout << "Purchase successful!" << endl;
        cout << "Spent: $" << cost << " | New balance: $" << acc->balance << endl;
    }
    
    void sellStock() {
        if (currentUserId == 0) {
            cout << "Please login first!" << endl;
            return;
        }
        
        string symbol;
        int qty;
        cout << "\n=== Sell Stock ===" << endl;
        cout << "Enter symbol: ";
        cin >> symbol;
        cout << "Enter quantity: ";
        cin >> qty;
        
        Stock* stock = stockBST.search(symbol);
        if (stock == NULL) {
            cout << "Stock not found!" << endl;
            return;
        }
        
        double revenue = stock->price * qty;
        Account* acc = userBST.search(currentUserId);
        
        orderQueue.enqueue("SELL", symbol, qty);
        cout << "Order placed. Processing..." << endl;
        
        // Process
        string type, sym;
        int quantity;
        orderQueue.dequeue(type, sym, quantity);
        
        acc->balance += revenue;
        stock->shares += qty;
        tradeStack.push("SELL", symbol, qty);
        
        Transaction t(nextTxId++, currentUserId, "SELL", symbol, revenue);
        transactionList.addTransaction(t);
        transactionBST.insert(t);
        activityStack.push("SELL " + symbol, revenue);
        
        cout << "Sale successful!" << endl;
        cout << "Earned: $" << revenue << " | New balance: $" << acc->balance << endl;
    }
    
    void viewAccount() {
        if (currentUserId == 0) {
            cout << "Please login first!" << endl;
            return;
        }
        
        Account* acc = userBST.search(currentUserId);
        if (acc != NULL) {
            acc->display();
        }
    }
    
    void viewTransactions() {
        if (currentUserId == 0) {
            cout << "Please login first!" << endl;
            return;
        }
        
        transactionList.displayByUser(currentUserId);
    }
    
    void viewRecentActivity() {
        activityStack.display();
    }
    
    void searchTransaction() {
        int txId;
        cout << "\nEnter Transaction ID: ";
        cin >> txId;
        
        Transaction* t = transactionBST.search(txId);
        if (t != NULL) {
            cout << "\nTransaction found:" << endl;
            t->display();
        } else {
            cout << "Transaction not found!" << endl;
        }
    }
};

// ==================== MAIN FUNCTION ====================

int main() {
    TradingSystem system;
    int choice;
    
    cout << "\n***** TRADING APPLICATION *****" << endl;
    
    while (true) {
        cout << "\n===== MAIN MENU =====" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "3. View Account Info" << endl;
        cout << "4. Deposit Money" << endl;
        cout << "5. View Stocks" << endl;
        cout << "6. Buy Stock" << endl;
        cout << "7. Sell Stock" << endl;
        cout << "8. View My Transactions" << endl;
        cout << "9. View Recent Activity" << endl;
        cout << "10. Search Transaction by ID" << endl;
        cout << "11. View All Accounts" << endl;
        cout << "12. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                system.createAccount();
                break;
            case 2:
                system.login();
                break;
            case 3:
                system.viewAccount();
                break;
            case 4:
                system.deposit();
                break;
            case 5:
                system.stockList.displayAll();
                break;
            case 6:
                system.buyStock();
                break;
            case 7:
                system.sellStock();
                break;
            case 8:
                system.viewTransactions();
                break;
            case 9:
                system.viewRecentActivity();
                break;
            case 10:
                system.searchTransaction();
                break;
            case 11:
                system.accountList.displayAll();
                break;
            case 12:
                cout << "Thank you for using Trading Application!" << endl;
                return 0;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
    
    return 0;
}