#include <iostream>
#include <map>
#include <set>
#include <string>
using namespace std;

map<char, set<char>> firstSets;
map<char, string> productions;
set<char> terminals;
set<char> nonTerminals;

set<char> computeFirst(char symbol);

int main() {
    int n;
    cout << "Enter number of productions: ";
    cin >> n;
    cin.ignore();

    cout << "Enter productions (e.g. E=TA|+):\n";
    for (int i = 0; i < n; i++) {
        string prod;
        getline(cin, prod);
        // prod example: E=TA|+
        char nonTerminal = prod[0];
        string right = prod.substr(2); // after '='
        productions[nonTerminal] = right;
        nonTerminals.insert(nonTerminal);
    }

    // Identify terminals: anything that is not a nonTerminal and not '|', '=' or '#'
    for (auto &p : productions) {
        string &rhs = p.second;
        for (char c : rhs) {
            if (!isupper(c) && c != '|' && c != '#')
                terminals.insert(c);
        }
    }

    // Compute FIRST sets for all non-terminals
    for (char nt : nonTerminals) {
        firstSets[nt] = computeFirst(nt);
    }

    // Display FIRST sets
    cout << "\nFIRST sets:\n";
    for (char nt : nonTerminals) {
        cout << "FIRST(" << nt << ") = { ";
        for (char c : firstSets[nt]) {
            if (c == '#')
                cout << "ε ";
            else
                cout << c << " ";
        }
        cout << "}\n";
    }

    return 0;
}

set<char> computeFirst(char symbol) {
    // If symbol is terminal, FIRST(symbol) = symbol itself
    if (terminals.count(symbol))
        return {symbol};

    set<char> result;
    string rhs = productions[symbol];

    // Split productions by '|'
    int start = 0;
    for (int i = 0; i <= (int)rhs.size(); i++) {
        if (i == (int)rhs.size() || rhs[i] == '|') {
            string prod = rhs.substr(start, i - start);
            start = i + 1;

            // For each production alternative
            bool epsilonFound = true;
            for (char ch : prod) {
                set<char> firstOfCh = computeFirst(ch);

                // Add all except epsilon
                for (char f : firstOfCh) {
                    if (f != '#')
                        result.insert(f);
                }

                // If epsilon in firstOfCh, continue to next symbol in prod
                if (firstOfCh.count('#') == 0) {
                    epsilonFound = false;
                    break;
                }
            }
            // If all symbols in prod have epsilon in FIRST, add epsilon to result
            if (epsilonFound)
                result.insert('#');
        }
    }

    return result;
}



IN-OUT
// Enter number of productions: 3
// Enter productions (e.g. E=TA|+):
// S=Bb|Cd
// B=aB|b
// C=cC|c

// FIRST sets:
// FIRST(B) = { a b }
// FIRST(C) = { c }
// FIRST(S) = { a b c }