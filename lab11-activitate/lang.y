%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
int yylex(void);
extern int yylineno;
extern FILE* yyin;
FILE* out_asm = NULL;

void yyerror(const char* s) { fprintf(stderr, "Eroare sintactica la linia %d: %s\n", yylineno, s); }

char* vars[256];
int var_count = 0;

void add_var(const char* name) {
    for (int i = 0; i < var_count; i++){
        if(strcmp(vars[i], name) == 0) {
            fprintf(stderr, "Eroare semantica la linia %d: variabila '%s' redeclarata.\n", yylineno, name);
            exit(1);
        }
    }
    vars[var_count++] = strdup(name);
}

void exists_var(const char* name){
    for (int i = 0; i < var_count; i++) {
        if (strcmp(vars[i], name) == 0) return;
    }
    fprintf(stderr, "Eroare semantica la linia %d: variabila '%s' nedeclarata.\n", yylineno, name);
    exit(1);
}

/* Functie helper pentru concatenarea fragmentelor de cod ASM */
char* emit(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    char* buf = (char*)malloc(len + 1);
    va_start(args, fmt);
    vsnprintf(buf, len + 1, fmt, args);
    va_end(args);
    return buf;
}
%}

%union {
    char* str;
}

%token INT MAIN CIN COUT RETURN SHR SHL
%token <str> ID CONST
%type <str> stmt_list stmt expr term factor
%%
program
    : INT MAIN '(' ')' '{' decl_list stmt_list RETURN CONST ';' '}'
      {
          fprintf(out_asm, "bits 32\n");
          fprintf(out_asm, "global main\n");
          fprintf(out_asm, "extern printf, scanf, exit\n\n");

          fprintf(out_asm, "section .data\n");
          fprintf(out_asm, "    fmt_in  db \"%%d\", 0\n");
          fprintf(out_asm, "    fmt_out db \"%%d\", 10, 0\n\n");

          fprintf(out_asm, "section .bss\n");
          for (int i = 0; i < var_count; i++) {
              fprintf(out_asm, "    var_%s resd 1\n", vars[i]);
          }

          fprintf(out_asm, "\nsection .text\n");
          fprintf(out_asm, "main:\n");
          fprintf(out_asm, "%s", $7);
          fprintf(out_asm, "    ; return %s\n", $9);
          fprintf(out_asm, "    push dword %s\n", $9);
          fprintf(out_asm, "    call exit\n");

          free($7);
          free($9);
      }
    ;
decl_list  : decl
           | decl_list decl
           ;
decl       : INT id_list ';'
           ;
id_list    : ID { add_var($1); free($1); }
           | id_list ',' ID { add_var($3); free($3); }
           ;
stmt_list  : stmt { $$ = $1; }
           | stmt_list stmt
           {
                 $$ = emit("%s%s", $1, $2);
                 free($1); free($2);
           }
           ;
stmt : ID '=' expr ';'
     {
         exists_var($1);
         $$ = emit("    ; %s = expr\n%s    pop eax\n    mov [var_%s], eax\n\n", $1, $3, $1);
         free($1); free($3);
     }
   | CIN SHR ID ';'
     {
         exists_var($3);
         $$ = emit("    ; cin >> %s\n    push dword var_%s\n    push dword fmt_in\n    call scanf\n    add esp, 8\n\n", $3, $3);
         free($3);
     }
   | COUT SHL ID ';'
     {
         exists_var($3);
         $$ = emit("    ; cout << %s\n    push dword [var_%s]\n    push dword fmt_out\n    call printf\n    add esp, 8\n\n", $3, $3);
         free($3);
     }
   ;
/* prioritatea si asociativitatea (stanga) sunt date de structura gramaticii, fara %left */
expr
    : expr '+' term
      {
          $$ = emit("%s%s    pop ebx\n    pop eax\n    add eax, ebx\n    push eax\n", $1, $3);
          free($1); free($3);
      }
    | expr '-' term
      {
          $$ = emit("%s%s    pop ebx\n    pop eax\n    sub eax, ebx\n    push eax\n", $1, $3);
          free($1); free($3);
      }
    | term
      { $$ = $1; }
    ;

term
    : term '*' factor
      {
          $$ = emit("%s%s    pop ebx\n    pop eax\n    imul eax, ebx\n    push eax\n", $1, $3);
          free($1); free($3);
      }
    | factor
      { $$ = $1; }
    ;

factor
    : '(' expr ')'
      { $$ = $2; }
    | ID
      {
          exists_var($1);
          $$ = emit("    push dword [var_%s]\n", $1);
          free($1);
      }
    | CONST
      {
          $$ = emit("    push dword %s\n", $1);
          free($1);
      }
    ;
%%

int main(int argc, char** argv) {
    if (argc < 2) {
            fprintf(stderr, "Utilizare: %s <fisier_sursa> [fisier_iesire.asm]\n", argv[0]);
            return 1;
    }
    if (!(yyin = fopen(argv[1], "r"))) {
        perror(argv[1]);
        return 1;
    }
    const char* out_name = (argc >= 3) ? argv[2] : "out.asm";
    if (!(out_asm = fopen(out_name, "w"))) {
        perror(out_name);
        return 1;
    }

    int res = yyparse();
    fclose(yyin);
    fclose(out_asm);

    if (res == 0) {
        printf("Compilare reusita! Codul ASM a fost generat in '%s'.\n", out_name);
        return 0;
    }
    return 1;
}
