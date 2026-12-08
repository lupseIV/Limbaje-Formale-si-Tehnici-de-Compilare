#pragma once

#include <map>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "Grammar.h"

// Element LR(1): [ P[prod].lhs -> alfa . beta , lookahead ], cu punctul pe pozitia dot.
struct Item {
    int prod;
    int dot;
    std::string lookahead;

    bool operator<(const Item& o) const {
        return std::tie(prod, dot, lookahead) < std::tie(o.prod, o.dot, o.lookahead);
    }
};

using State = std::set<Item>;

struct Action {
    enum Type { SHIFT, REDUCE, ACCEPT } type;
    int value;  // SHIFT: starea urmatoare, REDUCE: indicele productiei, ACCEPT: nefolosit

    bool operator==(const Action& o) const { return type == o.type && value == o.value; }
};

struct Conflict {
    int state;
    std::string terminal;
    Action first, second;
};

struct ParseResult {
    bool accepted = false;
    std::vector<int> reductions;          // productiile, in ordinea reducerilor
    size_t errorPos = 0;                  // pozitia (0-based) a simbolului la care a aparut eroarea
    std::string found;                    // simbolul gasit acolo
    std::vector<std::string> expected;    // terminalele acceptate in acel punct
};

class LR1 {
public:
    explicit LR1(const Grammar& g);

    // FIRST pentru fiecare neterminal (calcul iterativ, fara recursivitate).
    const std::map<std::string, std::set<std::string>>& first() const { return first_; }
    const std::vector<State>& states() const { return states_; }
    const std::vector<Conflict>& conflicts() const { return conflicts_; }
    bool isLR1() const { return conflicts_.empty(); }

    // Analiza unei secvente de terminale (fara '$', se adauga automat).
    ParseResult parse(const std::vector<std::string>& input) const;

    std::string itemToString(const Item& it) const;
    std::string actionToString(const Action& a) const;
    std::string conflictToString(const Conflict& c) const;

private:
    const Grammar& g_;
    std::map<std::string, std::set<std::string>> first_;
    std::vector<State> states_;
    std::map<std::pair<int, std::string>, int> transitions_;  // goto intre stari
    std::vector<std::map<std::string, Action>> action_;
    std::vector<std::map<std::string, int>> goto_;
    std::vector<Conflict> conflicts_;

    void computeFirst();
    // FIRST(Y_from ... Y_k lookahead): lookahead se adauga daca toti Yi pot deriva epsilon.
    std::set<std::string> firstOf(const std::vector<std::string>& seq, size_t from,
                                  const std::string& lookahead) const;
    State closure(State I) const;
    void buildCollection();
    void buildTable();
    void setAction(int state, const std::string& a, Action act);
};
