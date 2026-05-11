#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

// --- 1. THE CLASS ---
class Transaction {
public:
    string type;
    string category;
    double amount;

    Transaction(string t, string c, double a) {
        type = t;
        category = c;
        amount = a;
    }
};

// --- 2. HELPER FUNCTIONS (Must be above main) ---
void saveToFile(Transaction t) {
    ofstream outFile("finance_data.txt", ios::app); 
    if (outFile.is_open()) {
        outFile << t.type << " " << t.category << " " << t.amount << endl;
        outFile.close();
        cout << "✅ Saved to file!" << endl;
    }
}

void viewTransactions() {
    ifstream inFile("finance_data.txt");
    string type, cat;
    double amt;
    cout << "\n--- Transaction History ---" << endl;
    while (inFile >> type >> cat >> amt) {
        cout << type << " | " << cat << " | " << amt << endl;
    }
    inFile.close();
}

// --- 3. THE MAIN MANAGER ---
int main() {
    int choice;
    do {
        cout << "\n--- 💰 Personal Finance Tracker ---" << endl;
        cout << "1. Add Income\n2. Add Expense\n3. View All\n4. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: { // ADDING INCOME
                string cat; double amt;
                cout << "Enter Category: "; cin >> cat;
                cout << "Enter Amount: "; cin >> amt;
                Transaction temp("Income", cat, amt);
                saveToFile(temp);
                break;
            }
            case 2: { // ADDING EXPENSE
                string cat; double amt;
                cout << "Enter Category: "; cin >> cat;
                cout << "Enter Amount: "; cin >> amt;
                Transaction temp("Expense", cat, amt);
                saveToFile(temp);
                break;
            }
            case 3: { // VIEWING ALL
                viewTransactions();
                break;
            }
        }
    } while (choice != 4);
    return 0;
}