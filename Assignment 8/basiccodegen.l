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
if                  if
else                else
while               while
intconst            [0-9]+
fltconst            [0-9]+\.[0-9]*
op                  [+\-*/%=]
punc                [;,\.\(\)\[\]\{\}]
relop               [<>]
boolop              (\||&|!)
newline             \n


%%

{ws}                ;
{fltconst}          {yylval.fltconst = atof(yytext); return FLTCONST;}
{intconst}          {yylval.intconst = atoi(yytext); return INTCONST;}
{int}               {yylval.type = strdup("int");    return INT;}
{lng}               {yylval.type = strdup("long");   return LNG;}
{flt}               {yylval.type = strdup("float");  return FLT;}
{dbl}               {yylval.type = strdup("double"); return DBL;}
{strct}             {yylval.type = strdup("struct"); return STRCT;}
{if}                {return IF;}
{else}              {return ELSE;}
{while}             {return WHILE;}
{id}                {yylval.id = strdup(yytext); return ID;} 
{relop}             {return yytext[0];}
{boolop}            {return yytext[0];}
{op}                {return yytext[0];}
{punc}              {return yytext[0];}
{newline}           ;

%%

int yywrap() {return 1;}
