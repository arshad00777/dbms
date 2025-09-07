%{
#include <stdio.h>
#include "g2.tab.h"
%}

%option noyywrap
%option yylineno

WS      [ \t\r\f\v]+
ID      [A-Za-z_][A-Za-z0-9_]*
FLT1    [0-9]+\.[0-9]*([eE][+-]?[0-9]+)?
FLT2    \.?[0-9]+([eE][+-]?[0-9]+)
EXP     [0-9]+[eE][+-]?[0-9]+
IC      [0-9]+
STR     \"([^\"\\]|\\.)*\"

%%
{WS}                ;
\n                  ;

"start"             return START;
"end"               return END;
"int"               return INT;
"float"             return FLOAT;
"char"              return CHAR;
"bool"              return BOOL;
"if"                return IF;
"then"              return THEN;
"else"              return ELSE;
"while"             return WHILE;
"do"                return DO;
"out"               return OUT;
"read"              return READ;
"and"               return AND;
"or"                return OR;
"not"               return NOT;

":="                return ASSIGN;

";"                 return ';';
"("                 return '(';
")"                 return ')';
"{"                 return '{';
"}"                 return '}';
"+"                 return '+';
"-"                 return '-';
"*"                 return '*';
"/"                 return '/';
"="                 return '=';
"<"                 return '<';
">"                 return '>';

{STR}               return STR;
({FLT1}|{FLT2}|{EXP})  return FC;
{IC}                return IC;
{ID}                return ID;

.                   {
                        fprintf(stderr, "Unknown character '%s' at line %d\n", yytext, yylineno);
                    }
%%