%{
#include "lang.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
%}
%option noyywrap yylineno

%%
"int"                   { return INT; }
"main"                  { return MAIN; }
"cin"                   { return CIN; }
"cout"                  { return COUT; }
"return"                { return RETURN; }
">>"                    { return SHR; }
"<<"                    { return SHL; }
[a-zA-Z_][a-zA-Z0-9_]*  { yylval.str = strdup(yytext); return ID; }
0|[1-9][0-9]*           { yylval.str = strdup(yytext); return CONST; }
[-+*=;,(){}]            { return yytext[0]; }
"//".*                  { /* comentariu */ }
[ \t\r\n]+              { /* spatii albe */ }
.                       { fprintf(stderr, "Eroare lexicala la linia %d: '%s'\n", yylineno, yytext); exit(1); }
%%