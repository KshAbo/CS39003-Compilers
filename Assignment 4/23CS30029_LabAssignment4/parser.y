%{

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REQ  0
#define RBW  1
#define RSUF 2
#define RPRE 3

typedef struct range {
    int mode;
    int range1;
    int range2;
} range;

int yylex();
void yyerror(char *);

int STindex (char* );
char* STload (char* );
void STstore (char*, char* );

char* strCat(char*, char*);
char* strSub(char*, char*);
char* strExp(char*, int);
char* strRange(char*, range* r);

typedef struct {
   char* name;
   char* value;
} stpair;
stpair ST[4096];
int nstentry = 0;

%}


%union {
    int ival;
    char* sval;
    struct range* r;
}

%token <sval> ID REF STR 
%token <ival> NUM
%start P
%type <sval> P L E T B 
%type <ival> X
%type <r> R

%%

P   : L '\n'        { $$ = $1; }
    | L '\n' P      { $$ = $1; }
    ;

L   : ID '=' E      { STstore($1, $3); printf("\tStored %s = %s\n", $1, $3); }

E   : E '+' T       { $$ = strCat($1, $3); }
    | E '-' T       { $$ = strSub($1, $3); }
    | T             { $$ = $1; }
    ;

T   : T '[' R ']'   { $$ = strRange($1, $3); }
    | T '^' X       { $$ = strExp($1, $3); }
    | B             { $$ = $1; }
    ;

B   : STR           { $$ = $1; }
    | REF           { $$ = STload($1); }
    | '(' E ')'     { $$ = $2; }
    ;

R   : NUM           { range* temp = (range*)malloc(sizeof(range)); temp->mode = REQ; temp->range1 = $1, temp->range2 = -1; $$ = temp; }
    | NUM ',' NUM   { range* temp = (range*)malloc(sizeof(range)); temp->mode = RBW; temp->range1 = $1, temp->range2 = $3; $$ = temp; }
    | '<' NUM       { range* temp = (range*)malloc(sizeof(range)); temp->mode = RPRE; temp->range1 = $2, temp->range2 = -1; $$ = temp; }
    | '>' NUM       { range* temp = (range*)malloc(sizeof(range)); temp->mode = RSUF; temp->range1 = $2, temp->range2 = -1; $$ = temp; }
    ;

X   : NUM           { $$ = $1; }   

%%

void yyerror(char* msg){
    fprintf(stderr, "*** Error: %s\n", msg);
}