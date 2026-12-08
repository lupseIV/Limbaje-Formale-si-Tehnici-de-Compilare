// Partea 1: analiza sintactica LR(1) a unei secvente de intrare.
// Utilizare: ./lr1 <gramatica.txt> <secventa.txt>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Grammar.h"
#include "LR1.h"

static bool readSequence(const std::string& path, std::vector<std::string>& seq) {
    std::ifstream in(path);
    if (!in) return false;
    for (std::string w; in >> w;) seq.push_back(w);
    return true;
}

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Utilizare: " << argv[0] << " <gramatica.txt> <secventa.txt>\n";
        return 2;
    }

    Grammar g;
    std::string err;
    if (!g.readFromFile(argv[1], err)) {
        std::cerr << "Eroare gramatica: " << err << "\n";
        return 2;
    }

    std::cout << "Productii:\n";
    for (int p = 0; p < (int)g.P.size(); ++p)
        std::cout << "  (" << p << ") " << g.productionToString(p) << "\n";

    LR1 lr(g);
    std::cout << "\nFIRST:\n";
    for (const auto& [A, F] : lr.first()) {
        std::cout << "  FIRST(" << A << ") = {";
        bool firstElem = true;
        for (const auto& a : F) {
            std::cout << (firstElem ? " " : ", ") << a;
            firstElem = false;
        }
        std::cout << " }\n";
    }
    std::cout << "\nNumar stari LR(1): " << lr.states().size() << "\n";

    if (!lr.isLR1()) {
        std::cout << "\nGramatica NU este LR(1). Conflicte (" << lr.conflicts().size() << "):\n";
        for (const auto& c : lr.conflicts()) std::cout << "  " << lr.conflictToString(c);
        return 1;
    }
    std::cout << "Gramatica este LR(1) (tabel fara conflicte).\n";

    std::vector<std::string> seq;
    if (!readSequence(argv[2], seq)) {
        std::cerr << "Nu pot deschide secventa " << argv[2] << "\n";
        return 2;
    }

    ParseResult r = lr.parse(seq);
    if (!r.accepted) {
        std::cout << "\nSecventa NU este acceptata.\n";
        std::cout << "Eroare la simbolul #" << r.errorPos + 1 << " ('" << r.found << "'). Se astepta unul din: ";
        for (size_t i = 0; i < r.expected.size(); ++i) std::cout << (i ? ", " : "") << r.expected[i];
        std::cout << "\n";
        return 1;
    }

    std::cout << "\nSecventa este acceptata.\n";
    std::cout << "Sirul productiilor (ordinea reducerilor):";
    for (int p : r.reductions) std::cout << " " << p;
    std::cout << "\nSirul productiilor (derivare dreapta):  ";
    for (auto it = r.reductions.rbegin(); it != r.reductions.rend(); ++it) std::cout << " " << *it;
    std::cout << "\n\nDerivare dreapta:\n";
    for (auto it = r.reductions.rbegin(); it != r.reductions.rend(); ++it)
        std::cout << "  (" << *it << ") " << g.productionToString(*it) << "\n";
    return 0;
}
