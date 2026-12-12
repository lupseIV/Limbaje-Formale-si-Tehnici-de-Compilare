%{
#include <stdio.h>
#include <stdlib.h>
int yylex(void);
extern int yylineno;
extern FILE* yyin;
void yyerror(const char* s) { fprintf(stderr, "Eroare sintactica la linia %d: %s\n", yylineno, s); }
%}

%token INT MAIN CIN COUT RETURN SHR SHL ID CONST

%%
program    : INT MAIN '(' ')' '{' decl_list stmt_list RETURN CONST ';' '}'
           ;
decl_list  : decl
           | decl_list decl
           ;
decl       : INT id_list ';'
           ;
id_list    : ID
           | id_list ',' ID
           ;
stmt_list  : stmt
           | stmt_list stmt
           ;
stmt       : ID '=' expr ';'
           | CIN SHR ID ';'
           | COUT SHL ID ';'
           ;
/* prioritatea si asociativitatea (stanga) sunt date de structura gramaticii, fara %left */
expr       : expr '+' term
           | expr '-' term
           | term
           ;
term       : term '*' factor
           | factor
           ;
factor     : '(' expr ')'
           | ID
           | CONST
           ;
%%

int main(int argc, char** argv) {
    if (argc > 1 && !(yyin = fopen(argv[1], "r"))) { perror(argv[1]); return 1; }
    if (yyparse() == 0) { printf("Program corect lexical si sintactic.\n"); return 0; }
    return 1;
}
