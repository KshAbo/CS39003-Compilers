%{
    #include "y.tab.h"
%}

ws                  [ \t]+
alphabet_           [a-zA-Z_]
alphanumeric_       [a-zA-Z_0-9]
id                  {alphabet_}{alphanumeric_}*
void                void
uchr                unsigned{ws}char
chr                 char
srt                 (short|short{ws}int)
usrt                (unsigned{ws}short|unsigned{ws}short{ws}int)
int                 int
uint                (unsigned|unsigned{ws}int)
lng                 (long|long{ws}int)
ulng                (unsigned{ws}long|unsigned{ws}long{ws}int)
flt                 float
dbl                 double
strct               struct
num                 [0-9]+
punc                [;,*\[\]\{\}]
newline             \n


%%

{ws}                ;
{num}               {yylval.size = atoi(yytext);            return NUM;}
{void}              {yylval.type = strdup("void");          return VOID;}
{uchr}              {yylval.type = strdup("unsigned char"); return UCHR;}
{chr}               {yylval.type = strdup("char");          return CHR;}
{srt}               {yylval.type = strdup("short");         return SRT;}
{usrt}              {yylval.type = strdup("unsigned short");return USRT;}
{int}               {yylval.type = strdup("int");           return INT;}
{uint}              {yylval.type = strdup("unsigned");      return UINT;}
{lng}               {yylval.type = strdup("long");          return LNG;}
{ulng}              {yylval.type = strdup("unsigned long"); return ULNG;}
{flt}               {yylval.type = strdup("float");         return FLT;}
{dbl}               {yylval.type = strdup("double");        return DBL;}
{strct}             {yylval.type = strdup("struct");        return STRCT;}
{id}                {yylval.id = strdup(yytext); return ID;} 
{punc}              {return yytext[0];}
{newline}           ;

%%

int yywrap() {return 1;}
