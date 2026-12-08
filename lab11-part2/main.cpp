// Partea 2: analiza sintactica LR(1) a unui program MLP.
// Utilizare (din lab11-part2/): ./mlp_lr1 <sursa.cpp> [gramatica.txt]
//
// sursa --lexer--> FIP (+ TS, linie/coloana pt. fiecare atom)
//       --cod->atom (code_configs inversat)--> sir de terminale --LR(1)--> sirul productiilor
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "CodesTable.h"
#include "Grammar.h"
#include "LR1.h"
#include "Lexer.h"

namespace fs = std::filesystem;
using namespace std;

static void writeErrors(const fs::path& outDir, const vector<string>& lines) {
    ofstream err(outDir / "errors.txt");
    for (const auto& l : lines) {
        err << l << "\n";
        cout << l << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        cerr << "Utilizare: " << argv[0] << " <sursa.cpp> [gramatica.txt]\n";
        return 2;
    }
    string grammarPath = argc == 3 ? argv[2] : "gramatica_mlp.txt";

    unique_ptr<CodesTable> codes;
    try {
        codes = make_unique<CodesTable>("code_configs");
    } catch (const exception& e) {
        cerr << "Eroare configurare: " << e.what() << "\n";
        return 2;
    }

    // 1. gramatica + tabelul LR(1)
    Grammar g;
    string err;
    if (!g.readFromFile(grammarPath, err)) {
        cerr << "Eroare gramatica: " << err << "\n";
        return 2;
    }
    LR1 lr(g);
    if (!lr.isLR1()) {
        cout << "Gramatica " << grammarPath << " NU este LR(1). Conflicte (" << lr.conflicts().size() << "):\n";
        for (const auto& c : lr.conflicts()) cout << "  " << lr.conflictToString(c);
        return 1;
    }
    cout << "Gramatica " << grammarPath << ": " << g.P.size() << " productii, " << lr.states().size()
         << " stari LR(1), fara conflicte.\n";

    // terminalele gramaticii trebuie sa fie exact atomii din code_configs
    for (const auto& t : g.T) {
        if (!codes->hasAtom(t)) {
            cerr << "Eroare gramatica: terminalul '" << t << "' nu exista in code_configs\n";
            return 2;
        }
    }

    // 2. analiza lexicala -> FIP, TS
    LexResult lex;
    if (!lexFile(argv[1], *codes, lex)) {
        cerr << "Nu pot deschide " << argv[1] << "\n";
        return 2;
    }
    lex.fip.finalize(lex.ts.positionsById());

    fs::path src(argv[1]);
    fs::path outDir = src.parent_path() / (src.stem().string() + ".lex");
    fs::remove_all(outDir);
    fs::create_directories(outDir);
    if (!lex.ts.save((outDir / "TS.txt").string()) || !lex.fip.save((outDir / "FIP.txt").string())) {
        cerr << "Nu pot scrie in " << outDir << "\n";
        return 2;
    }

    if (!lex.errors.empty()) {
        vector<string> lines;
        for (const auto& e : lex.errors)
            lines.push_back(src.filename().string() + ":" + to_string(e.line) + ":" + to_string(e.col) +
                            ": eroare lexicala: " + e.message);
        lines.push_back("Analiza sintactica nu s-a efectuat (exista erori lexicale).");
        writeErrors(outDir, lines);
        return 1;
    }

    // 3. FIP -> sir de terminale (cod -> atom)
    vector<string> terminals;
    for (const auto& e : lex.fip.all()) terminals.push_back(codes->atom(e.code));

    // 4. analiza sintactica LR(1)
    ParseResult r = lr.parse(terminals);
    if (!r.accepted) {
        string where;
        if (r.errorPos < lex.positions.size()) {
            const auto& p = lex.positions[r.errorPos];
            where = to_string(p.line) + ":" + to_string(p.col);
        } else {
            where = to_string(lex.lastLine);
        }
        string found = r.found == Grammar::END ? "sfarsitul fisierului" : "'" + r.found + "'";
        string expected;
        for (size_t i = 0; i < r.expected.size(); ++i)
            expected += (i ? ", " : "") + (r.expected[i] == Grammar::END ? string("sfarsitul fisierului")
                                                                          : r.expected[i]);
        writeErrors(outDir, {src.filename().string() + ":" + where + ": eroare sintactica la " + found +
                                 " (atomul #" + to_string(r.errorPos + 1) + " din FIP); se astepta: " + expected});
        return 1;
    }

    ofstream out(outDir / "productii.txt");
    out << "# ordinea reducerilor\n";
    for (int p : r.reductions) out << p << " ";
    out << "\n# derivare dreapta (sirul productiilor)\n";
    for (auto it = r.reductions.rbegin(); it != r.reductions.rend(); ++it) out << *it << " ";
    out << "\n\n";
    for (auto it = r.reductions.rbegin(); it != r.reductions.rend(); ++it)
        out << "(" << *it << ") " << g.productionToString(*it) << "\n";

    cout << "Program corect sintactic: " << terminals.size() << " atomi, " << r.reductions.size()
         << " reduceri. Sirul productiilor in " << (outDir / "productii.txt").string() << "\n";
    return 0;
}
