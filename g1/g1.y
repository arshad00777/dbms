%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
void yyerror(const char *s);
%}

%start E

%token ID NUM

%left '+' '-'
%left '*' '/'

%%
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
  | NUM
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