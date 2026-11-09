 /* Practica 2 TC - Ejercicio 2
    Zakaria Larbi Bounsabia Dinedane (NIA 929443)
    Marca cada hilera h0 con 1- (gana el jugador 1) o 2- (gana el jugador 2).
    Se demuestra que gana el jugador 2 si y solo si h0 pertenece al lenguaje L
    (la hilera admite una semilla marcada valida); en otro caso gana el jugador 1.
    L se expresa como union de dos casos segun el simbolo marcado sea g o j. */
%option noyywrap
P0 (j*gj*gj*g)*j*
P1 {P0}gj*
JE g*(jg*jg*)*
JO {JE}jg*
L  (({P0}g{JE})|({P1}j{JO}))
%%
^{L}$      { printf("2-%s", yytext); }
^[gj]+$    { printf("1-%s", yytext); }
^\n        { printf("1-\n"); }
\n         { putchar('\n'); }
%%
int main() { yylex(); return 0; }
