#pragma once

#include <set>
#include <string>
#include <vector>

// O productie A -> X1 X2 ... Xk (rhs gol = epsilon).
struct Production {
    std::string lhs;
    std::vector<std::string> rhs;
    int line = 0;  // linia din fisierul gramaticii (0 = productia adaugata @S')
};

class Grammar {
public:
    static constexpr const char* EPS = "~";
    static constexpr const char* END = "$";

    std::vector<Production> P;
    std::set<std::string> N, T;
    std::string start;      // simbolul de start al gramaticii din fisier
    std::string augStart;   // simbolul de start adaugat (@S')

    // Intoarce false si completeaza err daca fisierul nu respecta formatul.
    bool readFromFile(const std::string& path, std::string& err);

    static bool isNonterminal(const std::string& s) { return s.size() > 1 && s[0] == '@'; }

    std::string productionToString(int p) const;
};
