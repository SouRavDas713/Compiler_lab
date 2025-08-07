#include <iostream>
#include <map>
#include <cctype>
#include <iomanip>
using namespace std;

int main() {
    // Step 1: Predefined variables (like declared in code)
    int a = 10, b = 20, c = 30, d = 40;

    // Step 2: Store variable names and their actual memory addresses
    map<string, void*> symbols;
    symbols["a"] = &a;
    symbols["b"] = &b;
    symbols["c"] = &c;
    symbols["d"] = &d;

    // Step 3: Take input expression from user (e.g., a + b * c)
    string expr;
    cout << "Enter expression: ";
    getline(cin, expr);

    // Step 4: Extract symbols (identifiers) used in expression
    map<string, void*> table;
    for (char ch : expr) {
        if (isalpha(ch)) { // only letters
            string s(1, ch); // convert char to string
            if (symbols.count(s)) {
                table[s] = symbols[s]; // add to table if found
            }
        }
    }

    // Step 5: Display the symbol table (only used symbols)
    cout << "\nSymbol Table:\n";
    cout << left << setw(10) << "Symbol"
         << setw(20) << "Address"
         << "Type\n";

    for (auto &e : table) {
        cout << left << setw(10) << e.first
             << setw(20) << e.second
             << "identifier\n"; // all are identifier type
    }

    // Step 6: Search a symbol entered by user
    string find;
    cout << "\nSearch symbol: ";
    cin >> find;

    if (table.count(find)) {
        cout << "YES, Address = " << table[find] << '\n';
    } else {
        cout << "NO, not found in expression\n";
    }

    return 0;
}




 IN-OUT
// Enter expression: a+b-c+2

// Symbol Table:
// Symbol    Address             Type
// a         0x64fe7c            identifier
// b         0x64fe78            identifier
// c         0x64fe74            identifier

// Search symbol: c
// YES, Address = 0x64fe74
