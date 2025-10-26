%{
#include <stdio.h>
#include <stdlib.h>

#define FDEFN 257
#define FCALL 258

int fdefn = 0, fcall = 0, lineno = 1;
char *lexeme;
%}

whitespace	[ \t]+
optwhitespace	[ \t]*
validname	[a-zA-Z_][a-zA-Z0-9_]*
invalidname	(if|for|while|switch|return)
invalidtype	(else|do)
leftparen	{optwhitespace}\(
ftypename       {validname}{whitespace}\*?{optwhitespace}{validname}

%%

{invalidtype}{whitespace}{invalidname}/{leftparen} { }
{invalidtype}{whitespace}{validname}/{leftparen} {
      lexeme = yytext;
      while ((*lexeme != ' ') && (*lexeme != '\t')) ++lexeme;
      while ((*lexeme == ' ') || (*lexeme == '\t')) ++lexeme;
      return FCALL;
   }
{ftypename}/{leftparen} {
      lexeme = yytext;
      return FDEFN;
   }
{invalidname}/{leftparen}  { }
{validname}/{leftparen} {
      lexeme = yytext;
      return FCALL;
   }
\n { ++lineno; }
.  { }

%%

int yywrap ()
{
   return 1;
}

void procinput ( char *ipname )
{
   int nexttoken;

   printf("\n\nProcessing input from %s\n", ipname);

   fdefn = fcall = 0; lineno = 1;
   while ((nexttoken = yylex())) {
      switch (nexttoken) {
         case FCALL: printf("\t\tFunction call at line %d: \"%s\"\n", lineno, lexeme);
                     ++fcall; break;
         case FDEFN: printf("\tFunction definition at line %d: \"%s\"\n", lineno, lexeme);
                     ++fdefn; break;
      }
   }

   printf("+++ %d function definitions found\n", fdefn);
   printf("+++ %d function calls found\n", fcall);
}

int main ( int argc, char *argv[] )
{
   int i;

   if (argc == 1) {
      procinput("stdin");
   } else {
      for (i=1; i<argc; ++i) {
         yyin = (FILE *)fopen(argv[i],"r");
         procinput(argv[i]);
         fclose(yyin);
      }
   }

   exit(0);
}
