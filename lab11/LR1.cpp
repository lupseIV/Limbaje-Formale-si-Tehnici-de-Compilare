#include "LR1.h"

#include <deque>

LR1::LR1(const Grammar& g) : g_(g) {
    computeFirst();
    buildCollection();
    buildTable();
}

// ---------------- FIRST (iterativ) ----------------
// Se parcurg toate productiile in mod repetat; fiecare trecere adauga in multimi
// ce se poate deduce din multimile curente. Ne oprim cand o trecere nu schimba nimic.
void LR1::computeFirst() {
    for (const auto& A : g_.N) first_[A];

    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& p : g_.P) {
            auto& F = first_[p.lhs];
            size_t before = F.size();

            bool allEps = true;  // toate simbolurile vazute pana acum pot deriva epsilon
            for (const auto& X : p.rhs) {
                if (!Grammar::isNonterminal(X)) {
                    F.insert(X);
                    allEps = false;
                    break;
                }
                const auto& FX = first_[X];
                for (const auto& a : FX)
                    if (a != Grammar::EPS) F.insert(a);
                if (!FX.count(Grammar::EPS)) {
                    allEps = false;
                    break;
                }
            }
            if (allEps) F.insert(Grammar::EPS);

            if (F.size() != before) changed = true;
        }
    }
}

std::set<std::string> LR1::firstOf(const std::vector<std::string>& seq, size_t from,
                                   const std::string& lookahead) const {
    std::set<std::string> res;
    for (size_t i = from; i < seq.size(); ++i) {
        const std::string& X = seq[i];
        if (!Grammar::isNonterminal(X)) {
            res.insert(X);
            return res;
        }
        const auto& FX = first_.at(X);
        for (const auto& a : FX)
            if (a != Grammar::EPS) res.insert(a);
        if (!FX.count(Grammar::EPS)) return res;
    }
    res.insert(lookahead);  // tot sufixul poate deriva epsilon
    return res;
}

// ---------------- closure / colectia canonica ----------------
// Pentru [A -> alfa . B beta, a] si fiecare B -> gama, b in FIRST(beta a):
// se adauga [B -> . gama, b]. Coada de lucru in loc de recursivitate.
State LR1::closure(State I) const {
    std::deque<Item> work(I.begin(), I.end());
    while (!work.empty()) {
        Item it = work.front();
        work.pop_front();
        const auto& rhs = g_.P[it.prod].rhs;
        if (it.dot >= (int)rhs.size()) continue;
        const std::string& B = rhs[it.dot];
        if (!Grammar::isNonterminal(B)) continue;

        auto lookaheads = firstOf(rhs, it.dot + 1, it.lookahead);
        for (int q = 0; q < (int)g_.P.size(); ++q) {
            if (g_.P[q].lhs != B) continue;
            for (const auto& b : lookaheads) {
                Item ni{q, 0, b};
                if (I.insert(ni).second) work.push_back(ni);
            }
        }
    }
    return I;
}

void LR1::buildCollection() {
    std::map<State, int> index;  // starea -> numarul ei (detectarea duplicatelor)
    std::deque<int> work;        // stari neprocesate

    State s0 = closure({Item{0, 0, Grammar::END}});
    index[s0] = 0;
    states_.push_back(s0);
    work.push_back(0);

    while (!work.empty()) {
        int i = work.front();
        work.pop_front();

        // goto(I, X) pentru fiecare simbol X aflat dupa punct: mutam punctul peste X
        std::map<std::string, State> kernels;
        for (const auto& it : states_[i]) {
            const auto& rhs = g_.P[it.prod].rhs;
            if (it.dot < (int)rhs.size())
                kernels[rhs[it.dot]].insert(Item{it.prod, it.dot + 1, it.lookahead});
        }

        for (auto& [X, kernel] : kernels) {
            State J = closure(kernel);
            auto found = index.find(J);
            int j;
            if (found == index.end()) {
                j = (int)states_.size();
                index[J] = j;
                states_.push_back(std::move(J));
                work.push_back(j);
            } else {
                j = found->second;
            }
            transitions_[{i, X}] = j;
        }
    }
}

// ---------------- tabelul ACTION / GOTO ----------------
void LR1::setAction(int state, const std::string& a, Action act) {
    auto& row = action_[state];
    auto it = row.find(a);
    if (it == row.end()) {
        row[a] = act;
        return;
    }
    if (it->second == act) return;
    for (const auto& c : conflicts_)  // nu raportam de doua ori acelasi conflict
        if (c.state == state && c.terminal == a &&
            ((c.first == it->second && c.second == act) || (c.first == act && c.second == it->second)))
            return;
    conflicts_.push_back({state, a, it->second, act});
}

void LR1::buildTable() {
    action_.assign(states_.size(), {});
    goto_.assign(states_.size(), {});

    for (int i = 0; i < (int)states_.size(); ++i) {
        for (const auto& it : states_[i]) {
            const auto& p = g_.P[it.prod];
            if (it.dot < (int)p.rhs.size()) {
                const std::string& a = p.rhs[it.dot];
                if (!Grammar::isNonterminal(a))
                    setAction(i, a, {Action::SHIFT, transitions_.at({i, a})});
            } else if (it.prod == 0) {
                setAction(i, Grammar::END, {Action::ACCEPT, 0});
            } else {
                setAction(i, it.lookahead, {Action::REDUCE, it.prod});
            }
        }
    }
    for (const auto& [key, j] : transitions_)
        if (Grammar::isNonterminal(key.second)) goto_[key.first][key.second] = j;
}

// ---------------- analiza ----------------
// Stiva tine perechi (simbol, stare). La reducere cu A -> alfa se scot |alfa| perechi,
// iar starea noua este GOTO[starea ramasa in varf][A].
ParseResult LR1::parse(const std::vector<std::string>& input) const {
    ParseResult r;
    std::vector<int> stateStack{0};
    std::vector<std::string> symStack;

    size_t pos = 0;
    while (true) {
        const std::string& a = pos < input.size() ? input[pos] : std::string(Grammar::END);
        int s = stateStack.back();
        auto it = action_[s].find(a);
        if (it == action_[s].end()) {
            r.errorPos = pos;
            r.found = a;
            for (const auto& [t, act] : action_[s]) r.expected.push_back(t);
            return r;
        }
        const Action& act = it->second;
        if (act.type == Action::SHIFT) {
            symStack.push_back(a);
            stateStack.push_back(act.value);
            ++pos;
        } else if (act.type == Action::REDUCE) {
            const auto& p = g_.P[act.value];
            for (size_t k = 0; k < p.rhs.size(); ++k) {
                symStack.pop_back();
                stateStack.pop_back();
            }
            symStack.push_back(p.lhs);
            stateStack.push_back(goto_[stateStack.back()].at(p.lhs));
            r.reductions.push_back(act.value);
        } else {
            r.accepted = true;
            return r;
        }
    }
}

// ---------------- afisare ----------------
std::string LR1::itemToString(const Item& it) const {
    const auto& p = g_.P[it.prod];
    std::string s = "[" + p.lhs + " ->";
    for (int k = 0; k <= (int)p.rhs.size(); ++k) {
        if (k == it.dot) s += " .";
        if (k < (int)p.rhs.size()) s += " " + p.rhs[k];
    }
    return s + " , " + it.lookahead + "]";
}

std::string LR1::actionToString(const Action& a) const {
    switch (a.type) {
        case Action::SHIFT: return "shift " + std::to_string(a.value);
        case Action::REDUCE:
            return "reduce (" + std::to_string(a.value) + ") " + g_.productionToString(a.value) +
                   "  [linia " + std::to_string(g_.P[a.value].line) + "]";
        default: return "accept";
    }
}

std::string LR1::conflictToString(const Conflict& c) const {
    bool rr = c.first.type == Action::REDUCE && c.second.type == Action::REDUCE;
    std::string s = std::string(rr ? "reduce/reduce" : "shift/reduce") + " in starea " +
                    std::to_string(c.state) + " pe terminalul '" + c.terminal + "':\n";
    for (const Action* a : {&c.first, &c.second}) {
        s += "    " + actionToString(*a) + "\n";
        if (a->type == Action::SHIFT) {
            // productiile care vor shift pe acest terminal
            std::set<int> prods;
            for (const auto& it : states_[c.state]) {
                const auto& rhs = g_.P[it.prod].rhs;
                if (it.dot < (int)rhs.size() && rhs[it.dot] == c.terminal) prods.insert(it.prod);
            }
            for (int p : prods)
                s += "        din (" + std::to_string(p) + ") " + g_.productionToString(p) +
                     "  [linia " + std::to_string(g_.P[p].line) + "]\n";
        }
    }
    return s;
}
