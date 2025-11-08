%{
    #include "y.tab.h"
%}

ws                  [ \t]+
alphabet_           [a-zA-Z_]
alphanumeric_       [a-zA-Z_0-9]
id                  {alphabet_}{alphanumeric_}*
void                void
int                 int
lng                 (long|long{ws}int)
flt                 float
dbl                 double
strct               struct
intconst            [0-9]+
fltconst            [0-9]+\.[0-9]*
op                  [+\-*/%=]
punc                [;,\.\(\)\[\]\{\}]
newline             \n


%%

{ws}                ;
{fltconst}          {yylval.fltconst = atof(yytext);        return FLTCONST;}
{intconst}          {yylval.intconst = atoi(yytext);        return INTCONST;}
{int}               {yylval.type = strdup("int");           return INT;}
{lng}               {yylval.type = strdup("long");          return LNG;}
{flt}               {yylval.type = strdup("float");         return FLT;}
{dbl}               {yylval.type = strdup("double");        return DBL;}
{strct}             {yylval.type = strdup("struct");        return STRCT;}
{id}                {yylval.id = strdup(yytext); return ID;} 
{op}                {return yytext[0];}
{punc}              {return yytext[0];}
{newline}           ;

%%

int yywrap() {return 1;}
