#include <iostream>
#include <map>
#include <set>
#include <string>
using namespace std;

map<char, set<char>> firstSets;
map<char, set<char>> followSets;
map<char, string> productions;
set<char> terminals;
set<char> nonTerminals;

set<char> computeFirst(char symbol);
void computeFollow();

int main() {
    int n;
    cout << "Enter number of productions: ";
    cin >> n;
    cin.ignore();

    char startSymbol = 0;  // to track start symbol (first non-terminal)

    cout << "Enter productions (e.g. E=TA|+):\n";
    for (int i = 0; i < n; i++) {
        string prod;
        getline(cin, prod);
        char nonTerminal = prod[0];
        if (i == 0)
            startSymbol = nonTerminal;  // first entered production is start symbol

        string right = prod.substr(2);
        productions[nonTerminal] = right;
        nonTerminals.insert(nonTerminal);
    }

    // Identify terminals
    for (auto &p : productions) {
        for (char c : p.second) {
            if (!isupper(c) && c != '|' && c != '#')
                terminals.insert(c);
        }
    }

    // Compute FIRST sets
    for (char nt : nonTerminals)
        firstSets[nt] = computeFirst(nt);

    // Initialize FOLLOW sets empty
    for (char nt : nonTerminals)
        followSets[nt] = {};

    // Assign $ to FOLLOW of start symbol
    followSets[startSymbol].insert('$');

    // Compute FOLLOW sets
    computeFollow();

    // Output FOLLOW sets
    cout << "\nFOLLOW sets:\n";
    for (char nt : nonTerminals) {
        cout << "FOLLOW(" << nt << ") = { ";
        for (char c : followSets[nt])
            cout << c << " ";
        cout << "}\n";
    }

    return 0;
}

set<char> computeFirst(char symbol) {
    if (terminals.count(symbol))
        return {symbol};

    set<char> result;
    string rhs = productions[symbol];
    int start = 0;
    for (int i = 0; i <= (int)rhs.size(); i++) {
        if (i == (int)rhs.size() || rhs[i] == '|') {
            string prod = rhs.substr(start, i - start);
            start = i + 1;

            bool epsilonFound = true;
            for (char ch : prod) {
                set<char> firstOfCh = computeFirst(ch);

                for (char f : firstOfCh)
                    if (f != '#') result.insert(f);

                if (firstOfCh.count('#') == 0) {
                    epsilonFound = false;
                    break;
                }
            }
            if (epsilonFound) result.insert('#');
        }
    }
    return result;
}

void computeFollow() {
    bool changed = true;

    while (changed) {
        changed = false;

        for (auto &p : productions) {
            char A = p.first;
            string rhs = p.second;

            int start = 0;
            for (int i = 0; i <= (int)rhs.size(); i++) {
                if (i == (int)rhs.size() || rhs[i] == '|') {
                    string prod = rhs.substr(start, i - start);
                    start = i + 1;

                    for (int pos = 0; pos < (int)prod.size(); pos++) {
                        char B = prod[pos];
                        if (!isupper(B)) continue;

                        // Look at symbols after B
                        bool epsilonInBeta = true;
                        set<char> firstBeta;

                        for (int k = pos + 1; k < (int)prod.size(); k++) {
                            char nextSym = prod[k];
                            set<char> firstNextSym = computeFirst(nextSym);

                            for (char f : firstNextSym)
                                if (f != '#') firstBeta.insert(f);

                            if (firstNextSym.count('#') == 0) {
                                epsilonInBeta = false;
                                break;
                            }
                        }

                        // Add FIRST(β) \ {ε} to FOLLOW(B)
                        int before = (int)followSets[B].size();
                        for (char c : firstBeta)
                            followSets[B].insert(c);

                        // If ε in FIRST(β) or β empty, add FOLLOW(A) to FOLLOW(B)
                        if (epsilonInBeta) {
                            for (char c : followSets[A])
                                followSets[B].insert(c);
                        }

                        if ((int)followSets[B].size() > before)
                            changed = true;
                    }
                }
            }
        }
    }
}


IN-OUT
// Enter number of productions: 3
// Enter productions (e.g. E=TA|+):
// S=Bb|Cd
// B=aB|#
// C=cC|b

// FOLLOW sets:
// FOLLOW(B) = { b }
// FOLLOW(C) = { d }
// FOLLOW(S) = { $ }