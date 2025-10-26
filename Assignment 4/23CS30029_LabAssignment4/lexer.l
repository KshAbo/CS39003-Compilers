%{
#include "y.tab.h"
%}

%x RVALUE

ws                  [ \t]+
alphabet_           [a-zA-Z_]
alphanumeric_       [a-zA-Z_0-9]
id                  {alphabet_}{alphanumeric_}*
str                 [a-zA-Z]+
ref                 \${id}
num                 [0-9]+
op                  [+-^=]
range               [\[\]\(\)<>,]
newline             \n


%%


<*>{ws}                { }
<INITIAL>{id}                { yylval.sval = strdup(yytext); return ID;}
<INITIAL>"="                { BEGIN RVALUE; return '='; }
<RVALUE>{ref}               { yytext++; yylval.sval = strdup(yytext); return REF;   }
<RVALUE>{str}               { yylval.sval = strdup(yytext); return STR;             }
<RVALUE>{num}               { yylval.ival = atoi(yytext); return NUM;               }
<RVALUE>{op}                { return yytext[0]; }
<RVALUE>{range}             { return yytext[0]; }
<*>{newline}           { BEGIN INITIAL; return '\n'; }


%%

int yywrap() {return 1;}