#pragma once
// Interfata lexerului (lexer.l): analizeaza tot fisierul si construieste FIP, TS
// si pozitia (linie, coloana) a fiecarei intrari din FIP.
#include "CodesTable.h"
#include "Fip.h"
#include "SymbolTable.h"
#include <string>
#include <vector>

struct SourcePos {
    int line;
    int col;
};

struct LexError {
    int line;
    int col;
    std::string message;
};

struct LexResult {
    Fip fip;
    SymbolTable ts;
    std::vector<SourcePos> positions;  // positions[i] = locul atomului fip.all()[i]
    std::vector<LexError> errors;
    int lastLine = 1;                  // ultima linie din fisier (pentru erori la final)
};

// Intoarce false daca fisierul nu poate fi deschis.
bool lexFile(const std::string& path, const CodesTable& codes, LexResult& out);
