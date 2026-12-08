/* Analizor lexical pentru MLP, adaptat din Lab 8: in loc sa intoarca cate un atom
 * parserului bison, parcurge tot fisierul si construieste lista de atomi (FIP),
 * TS si pozitia fiecarui atom (linie, coloana). Erorile lexicale sunt inregistrate,
 * textul gresit e sarit si analiza continua.
 */

%option noyywrap nounput noinput yylineno

%{
#include "Lexer.h"
#include <cstdio>
#include <string>
using namespace std;

static const CodesTable* codes = nullptr;
static LexResult* res = nullptr;

static int tokCol = 1;
static int nextCol = 1;
#define YY_USER_ACTION { tokCol = nextCol; nextCol += yyleng; }

static void lexError(const string& message) {
    res->errors.push_back({yylineno, tokCol, message});
}

// Cuvant cheie / operator / separator: (cod, -1) in FIP.
static void atom(AtomType type) {
    int code = codes->find(yytext, type);
    if (code == -1) {
        lexError(string("atom '") + yytext + "' missing from code_configs");
        return;
    }
    res->fip.add(code);
    res->positions.push_back({yylineno, tokCol});
}

// Identificator / constanta: adauga in TS, apoi (cod, id TS) in FIP.
static void symbol(SymbolKind kind) {
    bool isId = kind == SymbolKind::ID;
    res->fip.add(isId ? codes->idCode() : codes->constCode(), res->ts.add(yytext, kind));
    res->positions.push_back({yylineno, tokCol});
}
%}

LETTER      [A-Za-z_]
DIGIT       [0-9]
WORD        [A-Za-z0-9_]

/* <const_int>  ::= 0 | <cifra_nenula> {<cifra>}
   <const_real> ::= <const_int> . <sir_cifre>          ex: 0  42  3.14  0.5 */
INT         0|[1-9]{DIGIT}*
REAL        {INT}\.{DIGIT}+

%%

\n                  { nextCol = 1; }
[ \t\r]+            { /* spatiile albe separa atomii */ }

{REAL}              { symbol(SymbolKind::CONST); }
{INT}               { symbol(SymbolKind::CONST); }

 /* constanta lipita de litere/cifre (1abc, 09, 1e5, 3.14f): eroare, se sare */
({INT}|{REAL}){WORD}+ { lexError(string("invalid token '") + yytext + "'"); }

"#include"|"iostream"|"using"|"namespace"|"std"|"struct"|"int"|"double"|"main"|"return"|"cin"|"cout"|"endl"|"if"|"else"|"while" {
                      atom(AtomType::KEYWORD); }

{LETTER}{WORD}*     { symbol(SymbolKind::ID); }

"<<"|">>"|"<="|">="|"=="|"!="|"="|"+"|"-"|"*"|"/"|"<"|">" { atom(AtomType::OPERATOR); }

";"|","|"."|"{"|"}"|"("|")" { atom(AtomType::SEPARATOR); }

.                   { lexError(string("invalid character '") + yytext + "'"); }

%%

bool lexFile(const string& path, const CodesTable& codesTable, LexResult& out) {
    FILE* f = fopen(path.c_str(), "r");
    if (!f) return false;
    codes = &codesTable;
    res = &out;
    yyin = f;
    yylineno = 1;
    nextCol = 1;
    yylex();
    out.lastLine = yylineno;
    fclose(f);
    return true;
}
