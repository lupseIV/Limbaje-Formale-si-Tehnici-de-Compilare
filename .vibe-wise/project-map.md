# Project Map

## Purpose
Lab3 (in `Lab3/`): lexical analyzer that reads a source file in MLP (C++ subset defined in `Lab1AnalizatorLexical/SpecificareMPL(BNF)`) and outputs FIP and TS, reporting lexical errors with location.

## Requirements
- TS variant 1a: one table for both identifiers and constants.
- TS organization 2a: table ordered lexicographically.
- Implement the TS data structure.
- FIP + TS organized so that TS info for an atom is accessed in Theta(1) from FIP data.
- Save FIP and TS to files; TS position in FIP file = line number in TS file.
- Report lexical errors and where they occur.

## Components
- Implemented: `Lab3/SymbolTable.h/.cpp` – sorted std::vector TS, own binary search (lowerBound), add() returns stable id, positionsById(), save() ("text kind", line = position, 0-based).
- Implemented: `Lab3/Fip.h/.cpp` – (code, pos) entries, finalize(newPos) translates ids -> positions, save() ("code pos").
- Implemented: `Lab3/test_ts.cpp` – hand-fed test of "int b; a = b + 5;". `Lab3/README.md` documents 0-based numbering.
- Implemented: `Lab3/CodesTable.h/.cpp` – loads code_configs/{special,keywords,operators,separators}.txt ("atom code"), throws on duplicate atom/code; find(atom, type), idCode(), constCode().
- Implemented: `Lab3/FiniteAutomata.h/.cpp` – DFA from code_configs/automaton.txt ("start", "final S LABEL", "FROM SYM TO"; classes letter/digit/nonzero; literal before class).
- Implemented: `Lab3/AutomataScanner.h/.cpp` – longest match, labels ID/CONST/KEYWORD/OPERATOR/SEPARATOR, keyword lookup on ID, CONST followed by word char = invalid token, errors collected with line/col.
- Implemented: `Lab3/main.cpp` – `lexer <file>` -> <stem>.lex/ next to source (remove_all + recreate) with TS.txt, FIP.txt, errors.txt if any; exit 1 on errors.
- Prior work (reference only, learner chose "New project"): `Lab2/main.cpp` – tokenizer/classifier printing tokens + lexical errors.

## Main Flow
Chosen (not implemented):
scanner (finite automata, design TBD) --atom--> codes table lookup
  ID/CONST --> binary search in sorted vector TS (equal -> reuse id, else insert with new insertion-order id)
           --> FIP gets (code, id)
end of scan --> walk TS: newPos[id] = index --> rewrite FIP ids to positions (Theta(1) each)
            --> write TS file (line = position) and FIP file

## Data and Trust Boundaries
Input: local source text file. Output: FIP and TS files (names/format unknown).

## Build and Deployment
Lexer (run from Lab3/): `g++ -std=c++17 -o lexer main.cpp AutomataScanner.cpp FiniteAutomata.cpp CodesTable.cpp SymbolTable.cpp Fip.cpp`; also `Lab3/CMakeLists.txt` (copies code_configs to build dir).
Test: `g++ -std=c++17 -Wall -Wextra -o test_ts test_ts.cpp SymbolTable.cpp Fip.cpp && ./test_ts` (from Lab3/; writes ts.txt, fip.txt to cwd).

## Unknowns
- Atom codes table (how keywords/operators/separators/ID/CONST get codes)
- TS structure under ordered-lexicographic constraint + Theta(1) access from FIP
- When TS order is finalized vs. when FIP is written
- File formats, language/build

## Lab4 (`Lab4/`, started 2026-10-26)
Requirements: read FA (keyboard AND file); BNF/EBNF of file format; menu showing states, alphabet, transitions, final states; for DFA: accept check, longest accepted prefix; FA class; test file = DFA for C/C++ integer literals. FA read may be nondeterministic.
Implemented: `Lab4/FiniteAutomaton.h/.cpp` (stari/alfabet declared first, ranges a-b, transitions[state][symbol] = vector<int>, duplicates ignored, isDeterministic, accepts, longestAcceptedPrefix -> length or -1); `Lab4/main.cpp` (`./af <file>` or choose file/keyboard, STOP_AUTOMAT, menu 0-6); `Lab4/README.md` (EBNF); `Lab4/automate/exemplu_afd.txt`, `exemplu_afn.txt`.
Build: from Lab4/: `g++ -std=c++17 -Wall -Wextra -o af main.cpp FiniteAutomaton.cpp`.
Implemented: `Lab4/automate/literali_intregi.txt` – DFA for C/C++ integer literals (decimal, octal, hex, binary, ' separators, u/l/ll suffixes; 20 states).

## Lab7 (`Lab7/`, 2026-11-17)
FLEX lexer: `lexer.l` -> `flex -o lexer.cpp lexer.l && g++ -std=c++17 -o lexer lexer.cpp CodesTable.cpp SymbolTable.cpp Fip.cpp`. Prints atoms, writes <stem>.lex/{TS,FIP,errors}.txt like Lab6. flex not installed system-wide (needs `sudo apt install flex`).

## Tema 5 / lab11 – LR(1) (2026-12-08)
Part 1 implemented: `lab11/Grammar.h/.cpp` (@-prefixed nonterminals, space-separated, -> | ~ #, P[0] = augmented @S'), `lab11/LR1.h/.cpp` (iterative FIRST, firstOf, closure + canonical collection via worklist + map<State,int>, ACTION/GOTO, all conflicts, parse -> reductions or error pos + expected), `lab11/main.cpp` (`./lr1 <gramatica> <secventa>`), `lab11/README.md`, `lab11/teste/`.
Build (from lab11/): `g++ -std=c++17 -Wall -Wextra -o lr1 main.cpp Grammar.cpp LR1.cpp`.
Part 2 (FIP + MLP grammar): not designed yet.
Part 2 implemented in `lab11-part2/`: lexer.l (flex, whole file -> FIP/TS/positions), CodesTable reverse map, gramatica_mlp.txt (matched/unmatched instr, 286 states, 0 conflicts), main.cpp (`./mlp_lr1 <src> [grammar]`, output <stem>.lex/{FIP,TS,productii,errors}.txt).
Build (from lab11-part2/): `flex -o lexer.cpp lexer.l && g++ -std=c++17 -Wall -Wextra -o mlp_lr1 main.cpp lexer.cpp Grammar.cpp LR1.cpp CodesTable.cpp SymbolTable.cpp Fip.cpp`.
