%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
void yyerror(const char *s);
%}

%start P

%token ID IC FC STR
%token START END INT FLOAT CHAR BOOL IF THEN ELSE WHILE DO OUT READ AND OR NOT ASSIGN

%left OR
%left AND
%right NOT
%left '+' '-'
%left '*' '/'

%%
P
  : START DL SL END
  ;

DL
  : D DL
  | /* empty */
  ;

D
  : TY VL ';'
  ;

TY
  : INT
  | FLOAT
  | CHAR
  | BOOL
  ;

VL
  : ID VL
  | ID
  ;

SL
  : S SL
  | /* empty */
  ;

S
  : ES
  | IS
  | WS
  | IOS
  ;

ES
  : ID ASSIGN E ';'
  ;

IS
  : IF BE THEN SL END
  | IF BE THEN SL ELSE SL END
  ;

WS
  : WHILE BE DO SL END
  ;

IOS
  : OUT PE
  | READ ID
  ;

PE
  : E
  | STR
  ;

BE
  : BE OR AE
  | AE
  ;

AE
  : AE AND NE
  | NE
  ;

NE
  : NOT NE
  | '{' BE '}'
  | RE
  ;

RE
  : E '=' E
  | E '<' E
  | E '>' E
  ;

E
  : E '+' T
  | E '-' T
  | T
  ;

T
  : T '*' F
  | T '/' F
  | F
  ;

F
  : '(' E ')'
  | ID
  | IC
  | FC
  ;
%%

void yyerror(const char *s) {
	fprintf(stderr, "Parse error: %s\n", s);
}

int main(void) {
	if (yyparse() == 0) {
		printf("Valid\n");
		return 0;
	}
	return 1;
}