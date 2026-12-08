# Learning Progress

## FIP / TS design
- Introduced (AI explained): FIP = (atom code, posTS) pairs; codes table; posTS = -1 for non-TS atoms.
- Learner reasoning: sorted singly linked list to avoid shifting on middle insert; finalize FIP->TS positions only after all symbols are inserted (recognized position instability).
- Needs reinforcement: what FIP holds during scanning before positions are final (learner initially wrote poz_a during scan; shown counterexample of insertion before 'a').
- Demonstrated: repeated symbol -> single TS entry, new FIP entry with same position.
- Learner switched TS to vector for O(1) index access (build cost not a requirement).
- Corrected: lexer can't know variable values; TS stores symbol text (value field questioned, kind field floated by AI as option).
- Introduced (AI explained, on request as learner was stuck): two-pass vs insertion-order id + remap array for finalizing positions.

## Scanner
- Learner choice (proposed, not confirmed): scanner based on finite automata / regular languages, separate from Lab2 code.

- Demonstrated: sorted order makes duplicate check part of finding insertion spot (equal -> skip); chose binary search on sorted vector.
- Learner chose insertion-order id + translation table (reason given: two scans too expensive; AI noted both are linear). Concept explained by AI with worked example (learner said they didn't understand it yet).

- Learner decided: TS entry stores kind too; TS lines start at 1; -1 in FIP for non-TS atoms (no rationale given for kind).

- Learner changed numbering to 0-based (newPos[id] = index); AI flagged documenting it since editors count from 1.
- Learner proposed hash map for "implementarea structurilor de date"; AI explained hash = variant 2c, not ordered, conflicts with 2a.

- Learner chose std::vector + own binary search (hash idea was for speed). AI clarified "structuri cerute" = structure of the assigned variant (2a); flagged risk instructor may disallow STL.

- Implemented TS + FIP module (approved); test_ts passes.

## Pending decision
None. Scanner/codes/main implemented (approved); verified on cmmdc/eroare1/eroare2 + extra sample.
Learner decided: character classes letter/digit in automaton file; 123abc = error. Approved AI additions: nonzero class, labels, #include path, recovery, errors.txt format, folder next to source, CMake.
Learner decided (later turn): ID/CONST codes also in config; CodesTable validates uniqueness, error + stop on duplicates; one combined DFA loaded from config file by a FiniteAutomata class; codes files use (atom code) pairs. Learner didn't know scanner trace -> AI explained maximal munch trace of "x<=10;", labeled final states, keyword lookup on ID, 123abc trap.
Learner decided: AutomataScanner.h/.cpp (FA scanner now, not temporary); CodesTable class reading code_configs/ folder, one file per atom type, getters; output folder <name>.lex/ (e.g. cmmdc.lex/), overwritten if exists; errors.txt in that folder when errors found.
Asked: one combined DFA vs per-class automata; representation (table/switch/config file); trace of "x<=10;"; codes file line format; code uniqueness across files; where ID/CONST codes live.
Introduced (AI explained): how real lexers use DFAs (regex->NFA->DFA, table-driven vs hand-written switch), maximal munch, keyword priority via lookup.
Note: learner edited SymbolTable.cpp to use static_cast<int> (accepted).

## Lab4 – Finite automata (started 2026-10-26)
- Created empty `Lab4/` folder (user request). No design yet.
- Learner proposed (not confirmed): states = indices (start = index 0), alphabet in a map, final states = bool vector per index, transitions = vector of vectors; file format like Lab3 ("start q0", "q0 a q1", "final q1"); accepted = sequence leads to a final state.
- Learner said they don't know when an FA is nondeterministic -> AI explained NFA (several targets for same state+symbol) and DFA check.
- Learner decided: transitions[state][symbol] = vector of next states; DFA iff every list has size <= 1 (applied NFA concept correctly). States get next index on first appearance; start stored as separate marked index (replaces "start = index 0"). Keyboard input ends with a predefined stop sequence. Accepted = whole sequence consumed and current state final; no transition mid-sequence = rejected (demonstrated).
- Learner unsure: states/alphabet declared vs inferred -> AI gave tradeoffs (validation vs. less typing, large alphabet for C literals).
- Learner decided: states and alphabet declared explicitly (no reason given); ASCII ranges like a-b / 1-9 for consecutive chars; keyboard input ends at EOF.
- Longest prefix: learner proposed "remember the current sequence built" -> AI gave counterexample "0xg" (answer "0", built "0x").
- AI flagged risk: EOF closes cin; menu needs cin.clear() after (works in terminal, not with piped stdin).
- Demonstrated: longest prefix = remember the prefix at the last moment the walk was in a final state (fixed after 0xg counterexample).
- Learner decided: ranges allowed in alphabet and transitions; keyboard input ends with stop word STOP_AUTOMAT (switched from EOF after risk).
- Implemented (approved, incl. all proposed additions): FiniteAutomaton class, reader, menu, EBNF README, example DFA/NFA. Verified on examples, keyboard input, error cases.
- Learner decided: literal DFA covers decimal, octal, hex, binary + suffixes (no digit separator). Sketch so far: 0 then x -> hex; 0 then 1-7 -> octal.
- Learner decided: add ' digit separators after all. Demonstrated: "0" final; 0 + 0-7 octal; 0x not final; 0b not final, binary needs digits.
- AI flagged error: learner wrote hex digits as range "0-F" -> ASCII 0..F includes :;<=>?@ and misses a-f.
- Learner asked what suffixes are -> AI explained u/l/ll meaning, valid combos, and ' separator rules (between digits only).
- Demonstrated: decimal = 1-9 then 0-9*. Learner proposed: every base goes to a final suffix state (one state?) -> AI showed single state accepts uu/lll/lL; suffix states must remember what was seen.
- Demonstrated: separator state can't be shared, one per base (finality not stated).
- Learner stuck on suffixes, asked how -> AI gave the suffix state list (D, qU, ql, qL, qll, qUl, qUL, qEnd) with meanings + transitions for D and qU as worked example.
- Demonstrated: separator state not final. Learner filled ql l->qll, qL L->qLL (own qLL state), rest "and so on" -> AI proposed remaining suffix transitions (u after l/ll -> qEnd, qUl l / qUL L -> qEnd).
- Implemented (approved, incl. proposed suffix transitions): automate/literali_intregi.txt, 20 states; verified 16 accepted, 15 rejected, 7 prefix cases.
- Pending decision: none. Lab4 requirements all implemented.

## Lab7 – FLEX lexer (2026-11-17)
- Learner asked to skip learning for this lab ("i dont want to learn this write the code"); AI implemented directly, no design decisions by learner.
- Implemented: `Lab7/lexer.l` (flex rules for MLP atoms, reuses Lab6 CodesTable/SymbolTable/Fip). Restricted to the Lab1 BNF on user request: INT = 0|[1-9][0-9]*, REAL = INT.[0-9]+ (no hex/octal/suffix/exponent); literali.cpp removed from Lab7/teste.
- Pending decision: none.

## Tema 4 – BISON parser (started 2026-11-23)
- Learner decided: install bison/flex in WSL via apt (Bison 3.x, for -Wcounterexamples); reuse the Lab7 flex lexer.
- Learner decided: lexer tokenizes whole file first into a token list (alongside FIP, TS, lexical errors), parser consumes the list; main() in the .y file; stop at first syntax error.
- Learner thought dangling else binds to the OUTER if -> corrected: C/C++ binds else to nearest unmatched if (inner if-else is the single instr of outer if). Revisit.
- Pending decision: Design checkpoint — distinct token per atom (how), line numbers carried per token, parse or not when lexical errors exist, dangling-else fix (%prec/%nonassoc vs matched/unmatched grammar).
- Implementation checkpoint offered (Lab8/, Bison-generated token enum, Token{type,line,text}, BNF ; fix, syntax tests); learner chose Discuss. Asked whether full lexing pass before parsing is how real compilers work -> AI explained pull (on-demand) vs whole-file tokenization, lexer hack, examples. Design choice left to learner.
- Learner decided (revised): PULL lexing — Bison calls yylex() per token (replaces tokenize-first list). Open: what happens on a lexical error under pull; still write FIP/TS?
- Learner asked how real compilers handle lexical errors under pull -> AI explained: report diagnostic + skip/return error token, parser recovers, keep collecting diagnostics, emit no output if any error; -fmax-errors=1 style for stop-at-first. Decisions (lexical error policy, FIP/TS output) still learner's.
- Learner decided: lexical errors are recorded and lexing continues (bad text skipped). AI flagged interaction with stop-at-first-syntax-error (skipped token often causes syntax error -> run stops). Open: FIP/TS/errors.txt output.
- Learner decided: accept that lexing stops when parser hits first syntax error; write FIP.txt + TS.txt; errors.txt holds both lexical and syntax errors. Next: Implementation checkpoint (pull version).
- Implemented (approved) in Lab8/: Diagnostics.h, lexer.l (pull, one token per atom), parser.y (Bison-generated token enum, %precedence for dangling else — switched from %nonassoc per bison warning, same effect), README, 5 sintaxa_*.cpp tests. Verified: 0 conflicts; without precedence -> 1 S/R on else; all 12 tests give expected result.
- Pending decision: none. Offered: update Lab1 BNF file (extra ; in lista_citire) — not done.
- Learner asked for step-by-step explanations of lexer.l (sections, longest match/first rule tie-break, YY_USER_ACTION, no-return = skip) and parser.y (sections, %token enum, shift/reduce trace, %prec, yyerror/main). Explained; understanding not yet demonstrated.

## Tema 5 – LR(1) parser (started 2026-12-08, folder lab11/)
- Requirements: part 1 = CFG from file + input sequence -> production string or derivation tree, or error; check whether grammar is LR(1). Part 2 = parse MLP program from FIP + MLP grammar. FIRST/FOLLOW non-recursive (as in course).
- Pending decision: Build checkpoint asked — learner's overall approach (grammar file format, components, LR(1) table construction steps, output form). No design yet.
- Learner asked what a grammar, input sequence, list of productions and LR(1) are -> AI explained (CFG parts, terminal string, reverse rightmost derivation = reduction order, LR(1) = shift/reduce + 1 lookahead, conflicts = not LR(1), link to Bison LALR(1)) with id+id trace. Understanding not yet demonstrated. Build checkpoint still open.
- Learner proposed grammar file: uppercase = nonterminal, lowercase = terminal, start = S, one rule per line; reuse Lab10_activitate/main.cpp reader (single-char symbols, "A->alfa", '|' alternatives, '~' = epsilon, start = LHS of first rule).
- AI flagged: single-char symbols can't express MLP terminals (int, while, <=, ID, CONST, +, ;) or nonterminals (<expr>) for Part 2; augmented start S' needs a name too; S vs "first rule LHS" mismatch. Open: learner to decide symbol representation.
- Learner decided: nonterminals wrapped in <...> like BNF (replaces uppercase-letter convention). AI flagged clash with MLP terminals < <= << starting with '<'. Open: symbol separation (spaces?), '<' clash handling, in-program representation (string vs char).
- Learner decided: '@' prefix marks nonterminals (replaces <...>; reason: '@' not used by MLP). Resolves '<' clash. Still open: how a symbol ends (whitespace?), storage type.
- Learner decided: symbols separated by whitespace; stored as std::string. Design checkpoint for grammar file format offered (additions: '->', '|', '~' epsilon, start = LHS of first rule, '#' comments, augmented @S').
- Confirmed (design, not implemented): grammar file format incl. all proposed additions (-> , |, ~ epsilon, start = first LHS, augmented @S' auto-added, # comments).
- Next: Build checkpoint on FIRST (non-recursive). AI explained FIRST definition + epsilon case.
- Learner proposed FIRST: DFS from nonterminal; stop at terminal (add to set), continue to next symbol only if epsilon. Demonstrated: correct "continue past nullable symbol" rule.
- AI flagged: DFS is normally recursive (non-recursive needs explicit stack, not stated); cycles need visited; counterexample @A -> @A b | ~ (FIRST = {b, ε}) — nullability of @A unknown when revisited mid-DFS, so b gets missed. Open.
- Learner decided: FIRST by repeating passes over all productions until no set changes (fixed point; replaces DFS). Demonstrated after hint (AI hinted "multiple passes"; learner supplied stop condition). AI traced @A -> @A b | ~.
- Design checkpoint offered for FIRST (additions: ε stored as "~" in sets, FIRST(sequence) helper, FOLLOW not implemented since LR(1) doesn't need it).
- Confirmed (design, not implemented): FIRST fixed-point + additions (ε = "~", firstOf(sequence, a) helper, no FOLLOW, README note).
- AI explained LR(1) items, closure, goto, canonical collection with @S -> @C @C, @C -> c @C | d example. Build checkpoint: item/state representation + building the collection. Open.
- Learner decided: Item = struct {production index, dot position, lookahead string}. Open: state duplicate detection, non-recursive collection build.
- Learner decided: State = std::set<Item>; canonical collection built with worklist queue of unprocessed states (non-recursive). Duplicate detection method not stated -> AI proposes map<set<Item>, int> (proposal).
- AI explained ACTION/GOTO table filling rules + conflicts. Build checkpoint: conflict reporting policy, parser stack contents, output form. Open.
- Learner decided: report ALL conflicts with conflict type. Wants "line and col" -> AI flagged conflicts are in table (state, terminal), not source text; open what location to show.
- Learner's parse sketch: shift pushes symbol; reduce forms nonterminal and "pops everything"; accept = done. AI flagged: pop only |rhs| entries (counterexample E + id), stack needs states, next state from GOTO[exposed state][A]. Open.
- Learner asked which output is easier -> AI: production list (record index per reduce) easier than tree. Choice open.
- Learner decided: conflict report = state, terminal, type, competing productions + their grammar-file lines. Output = list of productions. Reduce pops rhs entries (learner said "rhs of the new state" — AI interpreted as |rhs| of reduced production). Still open: states on stack / GOTO after reduce.
- Demonstrated (after hint): stack holds states; after reduce, next state = GOTO[exposed top state][A]. Part 1 design complete.
- Implementation checkpoint offered for Part 1 (lab11/: Grammar, LR1 (FIRST, collection, table, parse), main, test grammars/sequences).
- Implemented (approved, incl. all proposed additions) lab11 Part 1: Grammar.h/.cpp, LR1.h/.cpp, main.cpp, README, teste/ (cc, expr, eps, ifelse, rr). Verified: cc 10 states, reductions 3 2 3 1; expr 22 states; ε grammar incl. empty sequence; errors with expected terminals; ifelse -> 1 S/R conflict state 11 'else'; rr -> R/R on '$'.
- Pending decision: Part 2 Build checkpoint — FIP codes -> grammar terminals, MLP grammar rewrite (dangling else conflict, extra ';' in lista_citire), lexer reuse.
- Learner removed the format comment block from lab11/Grammar.h (README still documents format; builds OK).
- Learner asked why augmented start @S' is needed -> AI explained: single accept condition (S on rhs: @E -> @E + @T, @S -> a @S b), start state from one item with lookahead $. Part 2 Build checkpoint still open.
- Learner decided: Part 2 in new folder lab11-part2/, reusing logic from previous labs (which lab not stated). AI noted Lab6 Fip has no line numbers; codes files give atom<->code. Open: lexer choice, code->terminal mapping, error location, dangling-else rewrite.
- Learner decided: reuse Lab8 flex lexer, adapted to produce a token list (with line numbers); map code -> terminal ("char" said; AI flagged must be string: while, <=). Dangling else: learner proposed mandatory {} on if/else bodies.
- AI flagged: mandatory braces changes the MLP language (Lab1 BNF allows braceless if; Lab8 tests sintaxa_else/sintaxa_if_imbricat would become errors); assignment asks to transform the grammar. Mentioned a language-preserving grammar rewrite exists (matched/unmatched). Decision open.
- Learner decided: matched/unmatched grammar rewrite (reason: keep MLP language unchanged). Didn't sketch split -> AI explained construction on small grammar (@I -> @M | @U ...). Build checkpoint: apply to MLP (while also ends in instr). Open.
- Demonstrated: while is matched iff body matched, unmatched iff body unmatched.
- Implementation checkpoint offered for Part 2 (lab11-part2/; other instrs matched, @instr -> @M | @U proposed by AI).
- Implemented (approved, incl. all proposed additions) lab11-part2/: lexer.l (Lab8 adapted to whole-file list + positions), Lexer.h, CodesTable byCode reverse map (atom(code), hasAtom), gramatica_mlp.txt (matched/unmatched), main.cpp, README, copied Grammar/LR1/SymbolTable/Fip/code_configs/teste + dangling_while.cpp, sintaxa_else_dublu.cpp. Verified: 58 productions, 286 states, 0 conflicts; naive if/else grammar -> 2 S/R on else; all 14 tests match Lab8 verdicts; dangling_while derivation binds else to inner if through while.
- Pending decision: none. Tema 5 implemented.
