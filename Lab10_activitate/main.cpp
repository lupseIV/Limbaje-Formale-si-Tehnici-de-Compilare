#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// Conventii fisier: o regula pe linie "A->alfa", alternative cu '|', epsilon = '~'.
// Neterminale = litere mari, restul caracterelor = terminale.
// Simbolul de start = membrul stang al primei reguli.
class Grammar {
public:
    std::set<char> N, T;
    char S = 0;
    std::vector<std::pair<char, std::string>> P;

    bool readFromFile(const std::string& path) {
        std::ifstream in(path);
        if (!in) return false;
        std::string line;
        while (std::getline(in, line)) {
            std::string l;
            for (char c : line) if (!std::isspace((unsigned char)c)) l += c;
            if (l.empty()) continue;
            size_t arrow = l.find("->");
            if (arrow != 1 || !std::isupper((unsigned char)l[0])) {
                std::cerr << "Regula invalida: " << line << "\n";
                return false;
            }
            char lhs = l[0];
            if (!S) S = lhs;
            N.insert(lhs);
            std::stringstream rhs(l.substr(3));
            std::string alt;
            while (std::getline(rhs, alt, '|')) {
                if (alt == "~") alt = "";  // epsilon
                for (char c : alt) (std::isupper((unsigned char)c) ? N : T).insert(c);
                P.push_back({lhs, alt});
            }
            if (l.back() == '|') P.push_back({lhs, ""});
        }
        return S != 0;
    }

    // Regulara (liniara la dreapta): A->a, A->aB,
    // sau S->epsilon doar daca S nu apare in membrul drept.
    bool isRegular() const {
        bool hasSEps = false, sOnRight = false;
        for (auto& [A, rhs] : P) {
            if (rhs.find(S) != std::string::npos) sOnRight = true;
            if (rhs.empty()) {
                if (A != S) return false;
                hasSEps = true;
            } else if (rhs.size() == 1) {
                if (!T.count(rhs[0])) return false;
            } else if (rhs.size() == 2) {
                if (!T.count(rhs[0]) || !N.count(rhs[1])) return false;
            } else {
                return false;
            }
        }
        return !(hasSEps && sOnRight);
    }
};

int main(int argc, char** argv) {
    std::string path = argc > 1 ? argv[1] : "grammar.txt";
    Grammar g;
    if (!g.readFromFile(path)) {
        std::cerr << "Nu pot citi gramatica din " << path << "\n";
        return 1;
    }
    std::cout << "N = { "; for (char c : g.N) std::cout << c << ' '; std::cout << "}\n";
    std::cout << "T = { "; for (char c : g.T) std::cout << c << ' '; std::cout << "}\n";
    std::cout << "S = " << g.S << "\n";
    std::cout << "Gramatica " << (g.isRegular() ? "ESTE" : "NU este") << " regulara.\n";
}