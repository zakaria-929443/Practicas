 /* Practica 2 TC - Ejercicio 1
    Zakaria Larbi Bounsabia Dinedane (NIA 929443) */
%option noyywrap
%x BLOQUEC REGLAS ACCION COMACC CODIGO
%{
#include <stdio.h>
int c1=0, c2=0, c3=0, r=0;   /* C1,C2,C3,R de la salida */
int prof=0, nl=0;            /* profundidad de llaves y saltos de la accion actual */


%}
%%
^"%{"             { BEGIN(BLOQUEC); }
^"%%"             { BEGIN(REGLAS); }
.                 { }
\n                { }

<BLOQUEC>^"%}"    { BEGIN(INITIAL); }
<BLOQUEC>\n       { c1++; }
<BLOQUEC>.        { }

<REGLAS>^"%%"      { BEGIN(CODIGO); }
<REGLAS>^[^ \t\n]+ { }
<REGLAS>"{"        { r++; prof=1; nl=0; BEGIN(ACCION); }
<REGLAS>.          { }
<REGLAS>\n         { }

<ACCION>\"[^\"\n]*\"  { }
<ACCION>"//"[^\n]*    { }
<ACCION>"/*"         { BEGIN(COMACC); }
<ACCION>"{"          { prof++; }
<ACCION>"}"          { prof--; if(prof==0){ c2+=nl+1; BEGIN(REGLAS); } }
<ACCION>\n           { nl++; }
<ACCION>.            { }

<COMACC>"*/"           { BEGIN(ACCION); }
<COMACC>\n             { nl++; }
<COMACC>.              { }

<CODIGO>\n           { c3++; }
<CODIGO>.            { }
%%
int main() {
    yylex();
    printf("C1:%d\n", c1);
    printf("C2:%d\n", c2);
    printf("C3:%d\n", c3);
    printf("R:%d\n", r);
    return 0;
}
