# Tema 5 – Analiza sintactica LR(1)

## Partea 1: analiza unei secvente de intrare

Compilare (din `lab11/`):

    g++ -std=c++17 -Wall -Wextra -o lr1 main.cpp Grammar.cpp LR1.cpp

Rulare:

    ./lr1 <gramatica.txt> <secventa.txt>

Programul afiseaza productiile numerotate, multimile FIRST, numarul de stari LR(1),
apoi fie conflictele (gramatica nu e LR(1)), fie rezultatul analizei secventei.
Cod de iesire: 0 = acceptata, 1 = neacceptata / gramatica nu e LR(1), 2 = eroare de fisier.

### Formatul gramaticii

    gramatica  = { linie } ;
    linie      = regula | comentariu | linie_goala ;
    regula     = neterminal "->" alternativa { "|" alternativa } ;
    alternativa= "~" | simbol { simbol } | (nimic) ;
    neterminal = "@" caracter { caracter } ;
    simbol     = neterminal | terminal ;
    comentariu = "#" { caracter } ;

- simbolurile sunt separate prin spatii (pot avea oricate caractere: `while`, `<=`, `ID`)
- tot ce incepe cu `@` e neterminal, orice altceva e terminal
- `~` (sau o alternativa goala) = epsilon; `$` e rezervat (sfarsitul intrarii)
- simbolul de start = membrul stang al primei reguli; programul adauga singur
  productia (0) `@S' -> @S`

Exemplu:

    @E -> @E + @T | @T
    @T -> id

### Formatul secventei

Terminale separate prin spatii, de ex. `id + id`.

### Iesire

- **sirul productiilor** in ordinea reducerilor si inversat (= derivarea dreapta);
- la eroare: pozitia simbolului (numerotare de la 1), simbolul gasit si terminalele asteptate;
- daca tabelul are conflicte: tipul (shift/reduce, reduce/reduce), starea, terminalul si
  productiile implicate, cu linia lor din fisierul gramaticii.

## Algoritmi

- **FIRST** – nerecursiv: se parcurg toate productiile in mod repetat, adaugand in multimi
  ce se poate deduce; se opreste cand o trecere completa nu mai schimba nimic.
- **FOLLOW** nu este necesar: la LR(1) lookahead-urile se calculeaza cu FIRST(beta a).
- **closure** si **colectia canonica** – cu coada de lucru (fara recursivitate);
  starile sunt `std::set<Item>`, iar duplicatele se detecteaza cu `std::map<State, int>`.
- **Tabelul** ACTION/GOTO; o celula cu doua actiuni diferite = conflict => gramatica nu e LR(1).
- **Analiza**: stiva de (simbol, stare); reducerea cu `A -> alfa` scoate |alfa| perechi si
  pune `GOTO[starea din varf][A]`.

## Teste (`teste/`)

| Gramatica | Ce verifica | Secvente |
|---|---|---|
| `gram_cc.txt` | exemplul de la curs (10 stari) | `seq_cc_ok`, `seq_cc_err` |
| `gram_expr.txt` | recursivitate la stanga, precedenta | `seq_expr_ok`, `seq_expr_err`, `seq_expr_err2` |
| `gram_eps.txt` | epsilon, FIRST cu `@A -> @A b \| ~` | `seq_eps_ok`, `seq_eps_gol` (vida), `seq_eps_err` |
| `gram_ifelse.txt` | conflict shift/reduce (dangling else) | `seq_ifelse` |
| `gram_rr.txt` | conflict reduce/reduce | `seq_rr` |
