%{
#include <stdio.h>
#include "g1.tab.h"
%}

%option noyywrap
%option yylineno

WS      [ \t\r\f\v]+
ID      [A-Za-z_][A-Za-z0-9_]*
NUM     [0-9]+

%%
{WS}            ;
\n              ;

\+              return '+';
-               return '-';
\*              return '*';
/               return '/';
\(              return '(';
\)              return ')';

{ID}            return ID;
{NUM}           return NUM;

.               {
                    fprintf(stderr, "Unknown character '%s' at line %d\n", yytext, yylineno);
                }
%%