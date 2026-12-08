# Tema 5 – Partea a doua: analiza LR(1) a unui program MLP

## Flux

    sursa.cpp --lexer.l--> FIP + TS (+ linie/coloana pentru fiecare atom)
              --cod -> atom (code_configs citite invers)--> sir de terminale
              --LR(1) (gramatica_mlp.txt)--> sirul productiilor | eroare

- `lexer.l` – lexerul din Lab 8, modificat: nu mai intoarce atomi catre bison, ci parcurge
  tot fisierul si construieste FIP, TS si pozitia fiecarei intrari din FIP.
- `CodesTable` – pe langa atom -> cod tine si tabela inversa `byCode` (cod -> atom);
  `atom(code)` transforma codul din FIP in terminalul gramaticii (`19` -> `+`, `0` -> `ID`).
- `Grammar`, `LR1` – copiate din `lab11/` (Partea 1), neschimbate.
- `gramatica_mlp.txt` – gramatica MLP in formatul `@neterminal`; terminalele sunt exact
  atomii din `code_configs/`. Programul verifica asta la pornire.

## Gramatica: dangling else

Varianta directa din BNF (`if ( c ) instr | if ( c ) instr else instr`) nu e LR(1):
2 conflicte shift/reduce pe `else`. LR(1) nu are `%prec` ca bison, asa ca gramatica e
rescrisa, fara a schimba limbajul:

- `@instr_m` (matched): orice `if` din ea are `else`;
- `@instr_u` (unmatched): se termina cu un `if` fara `else`;
- intre `if ( ... )` si `else` poate sta doar `@instr_m` => `else` apartine celui mai apropiat `if`;
- `while` are categoria corpului sau; celelalte instructiuni sunt matched.

Rezultat: 58 productii, 286 stari LR(1), 0 conflicte.

Alte diferente fata de BNF (acelasi limbaj): `;` in plus din `<lista_citire>` eliminat,
liste cu recursivitate la stanga.

## Build si rulare (din lab11-part2/)

    flex -o lexer.cpp lexer.l
    g++ -std=c++17 -Wall -Wextra -o mlp_lr1 main.cpp lexer.cpp Grammar.cpp LR1.cpp CodesTable.cpp SymbolTable.cpp Fip.cpp
    ./mlp_lr1 teste/cmmdc.cpp [gramatica.txt]

Iesire in `teste/<nume>.lex/`: `FIP.txt`, `TS.txt`, iar
- program corect: `productii.txt` (ordinea reducerilor, derivarea dreapta, productiile), cod 0;
- erori lexicale: toate in `errors.txt`, analiza sintactica nu se mai face, cod 1;
- eroare sintactica: `fisier:linie:coloana`, atomul gasit, pozitia lui in FIP si terminalele asteptate, cod 1;
- gramatica nu e LR(1): se afiseaza conflictele, cod 1.

## Teste (`teste/`)

| Fisier | Rezultat |
|---|---|
| cerc, cmmdc, suma, fara_spatii, sintaxa_if_imbricat | corect |
| dangling_while | corect; `else` legat de `if`-ul interior, prin `while` |
| eroare1, eroare2, eroare3, sintaxa_lexical | erori lexicale |
| sintaxa_acolada (lipseste `}`), sintaxa_else (`else` fara `if`), sintaxa_else_dublu, sintaxa_lipsa_pv (lipseste `;`) | eroare sintactica |
