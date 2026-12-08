#include "Grammar.h"

#include <fstream>
#include <sstream>

bool Grammar::readFromFile(const std::string& path, std::string& err) {
    std::ifstream in(path);
    if (!in) {
        err = "nu pot deschide fisierul " + path;
        return false;
    }

    P.clear();
    N.clear();
    T.clear();
    start.clear();
    P.push_back({});  // loc rezervat pentru @S' -> start

    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        std::istringstream ss(line);
        std::vector<std::string> tok;
        for (std::string w; ss >> w;) tok.push_back(w);
        if (tok.empty() || tok[0][0] == '#') continue;

        std::string where = path + ":" + std::to_string(lineNo) + ": ";
        if (tok.size() < 2 || !isNonterminal(tok[0]) || tok[1] != "->") {
            err = where + "regula trebuie sa aiba forma '@A -> ...'";
            return false;
        }
        const std::string& lhs = tok[0];
        if (start.empty()) start = lhs;
        N.insert(lhs);

        std::vector<std::string> alt;
        auto flush = [&]() {
            P.push_back({lhs, alt, lineNo});
            alt.clear();
        };
        for (size_t i = 2; i < tok.size(); ++i) {
            const std::string& s = tok[i];
            if (s == "|") {
                flush();
            } else if (s == EPS) {
                // epsilon: nu adauga nimic in membrul drept
            } else if (s == END) {
                err = where + "simbolul '$' este rezervat pentru sfarsitul intrarii";
                return false;
            } else {
                alt.push_back(s);
                if (isNonterminal(s)) N.insert(s);
                else T.insert(s);
            }
        }
        flush();
    }

    if (start.empty()) {
        err = path + ": gramatica nu contine nicio regula";
        return false;
    }

    // orice neterminal folosit trebuie sa aiba cel putin o productie
    std::set<std::string> defined;
    for (size_t p = 1; p < P.size(); ++p) defined.insert(P[p].lhs);
    for (const auto& A : N) {
        if (!defined.count(A)) {
            err = path + ": neterminalul " + A + " este folosit dar nu are nicio productie";
            return false;
        }
    }

    augStart = start + "'";
    while (N.count(augStart)) augStart += "'";
    N.insert(augStart);
    P[0] = {augStart, {start}, 0};
    return true;
}

std::string Grammar::productionToString(int p) const {
    std::string s = P[p].lhs + " ->";
    if (P[p].rhs.empty()) return s + " " + EPS;
    for (const auto& x : P[p].rhs) s += " " + x;
    return s;
}
