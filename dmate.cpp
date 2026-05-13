/*
Dorm-Mate: A Shared Expense and Grocery Coordinator
Author: Joseph Rain E. Parajas | CC 102 | CS-1204 | May 4, 2026
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <iomanip>
using namespace std;

map<string, float> members;
vector<string>     expenses;
vector<string>     grocery;

void save_all() {
    ofstream m("members.txt"), e("expenses.txt"), g("grocery.txt");
    for (auto& p : members)  m << p.first << "\n" << p.second << "\n";
    for (auto& s : expenses) e << s << "\n";
    for (auto& s : grocery)  g << s << "\n";
}

void load_all() {
    string line; float bal;
    ifstream m("members.txt");
    while (getline(m, line)) { m >> bal; m.ignore(); members[line] = bal; }
    ifstream e("expenses.txt");
    while (getline(e, line)) expenses.push_back(line);
    ifstream g("grocery.txt");
    while (getline(g, line)) grocery.push_back(line);
}

void show_members() {
    cout << "\n-- Roommates --\n";
    if (members.empty()) { cout << "No roommates yet.\n"; return; }
    int i = 1;
    for (auto& p : members) cout << i++ << ". " << p.first << "\n";
}

void add_member() {
    string name;
    cout << "Name: "; cin.ignore(); getline(cin, name);
    if (members.count(name)) { cout << "Already exists.\n"; return; }
    members[name] = 0;
    save_all();
    cout << name << " added.\n";
}

void remove_member() {
    show_members();
    if (members.empty()) return;
    string name;
    cout << "Name to remove: "; cin.ignore(); getline(cin, name);
    if (!members.count(name)) { cout << "Not found.\n"; return; }
    members.erase(name);
    save_all();
    cout << name << " removed.\n";
}

void log_expense() {
    if (members.empty()) { cout << "Add roommates first.\n"; return; }
    string payer, desc; float amount;
    show_members();
    cout << "Who paid: "; cin.ignore(); getline(cin, payer);
    if (!members.count(payer)) { cout << "Not found.\n"; return; }
    cout << "Description: "; getline(cin, desc);
    cout << "Amount (PHP): "; cin >> amount;

    float share = amount / members.size();
    for (auto& p : members)
        p.second += (p.first == payer) ? amount - share : -share;

    ostringstream rec;
    rec << fixed << setprecision(2)
        << payer << " | " << desc << " | PHP " << amount
        << " | Share: PHP " << share;
    expenses.push_back(rec.str());
    save_all();
    cout << fixed << setprecision(2) << "Share: PHP " << share << " each. Saved!\n";
}

void show_expenses() {
    cout << "\n-- Expense Log --\n";
    if (expenses.empty()) { cout << "No expenses yet.\n"; return; }
    int i = 1;
    for (auto& e : expenses) cout << i++ << ". " << e << "\n";
}

void show_grocery() {
    cout << "\n-- Grocery List --\n";
    if (grocery.empty()) { cout << "List is empty.\n"; return; }
    int i = 1;
    for (auto& g : grocery) cout << i++ << ". " << g << "\n";
}

void add_grocery() {
    string item;
    cout << "Item: "; cin.ignore(); getline(cin, item);
    for (auto& g : grocery)
        if (g == item) { cout << "Already on the list.\n"; return; }
    grocery.push_back(item);
    save_all();
    cout << item << " added.\n";
}

void remove_grocery() {
    show_grocery();
    if (grocery.empty()) return;
    int n; cout << "Remove #: "; cin >> n;
    if (n < 1 || n > (int)grocery.size()) { cout << "Invalid.\n"; return; }
    cout << grocery[n-1] << " removed.\n";
    grocery.erase(grocery.begin() + n - 1);
    save_all();
}

void show_settlement() {
    cout << "\n-- Settlement Report --\n";
    if (members.empty()) { cout << "No roommates.\n"; return; }
    string div(46, '-');
    cout << left << setw(20) << "Roommate" << setw(14) << "Balance" << "Status\n" << div << "\n";
    for (auto& p : members) {
        string s = p.second > 0.01f ? "Is owed" : p.second < -0.01f ? "Owes" : "Settled";
        cout << setw(20) << p.first << "PHP "
             << setw(10) << fixed << setprecision(2) << p.second << s << "\n";
    }
    cout << div << "\n";
}

int main() {
    load_all();
    int c;
    do {
        cout << "\n================================\n"
             << "          DORM-MATE\n"
             << "   Shared Expense Coordinator\n"
             << "================================\n"
             << " [MEMBERS]\n  1. Add Roommate\n  2. Remove Roommate\n  3. View Roommates\n"
             << " [EXPENSES]\n  4. Log Shared Expense\n  5. View Expense Log\n"
             << " [GROCERY]\n  6. Add Grocery Item\n  7. View Grocery List\n  8. Remove Grocery Item\n"
             << " [REPORT]\n  9. Settlement Report\n  0. Exit\n"
             << "================================\nChoice: ";
        cin >> c;

        switch (c) {
            case 1: add_member();      break;
            case 2: remove_member();   break;
            case 3: show_members();    break;
            case 4: log_expense();     break;
            case 5: show_expenses();   break;
            case 6: add_grocery();     break;
            case 7: show_grocery();    break;
            case 8: remove_grocery();  break;
            case 9: show_settlement(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (c != 0);
    return 0;
}
    