%{
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #define SIZE 4096

    char* Void   =          "void";
    char* Char   =          "char";
    char* Uchar  =          "unsigned char";
    char* Short  =          "short";
    char* Ushort =          "unsigned short";
    char* Int    =          "int";
    char* Uint   =          "unsigned int";
    char* Long   =          "long";
    char* Ulong  =          "unsigned long";
    char* Float  =          "float";
    char* Double =          "double";

    int yylex();
    void yyerror(char*);
    int global_width = 0;

    typedef struct  tt_tuple {
        int type_index;
        int width;
        char* type;
    } tt_tuple;

    typedef struct TT {
        tt_tuple table[SIZE];
        int size;
    } TT;
    TT typeTable = {{}, 0};

    typedef struct st_tuple {
        char* name;
        int offset;
        int type_index; 
    } st_tuple;

    typedef struct ST {
        st_tuple table[SIZE];
        int size;
    } ST;
    ST symbolTable = {{}, 0};

    typedef struct type_spec {
        int width;
        char* type;
        char* id;
    } type_spec;

    void STstore(ST* table, char* id, int type_index);
    int STsearch(ST* table, char* id);
    void TTstore(TT* table, int width, char* type);
    int TTsearch(TT* table, char* type);
    char* strCat(char* a, char* b);
    int Width(char* type);

%}

%union {
    char* id;
    char* type;
    unsigned size;
    struct type_spec* spec;
}

%token<id> ID
%token<size> NUM
%token<type> VOID UCHR CHR SRT USRT INT UINT LNG ULNG FLT DBL
%type<spec> PROG DECLIST DECL BASIC VARLIST VAR DIM V0 V1 V2 V3 V4 D1
%start PROG


%%


PROG    : DECLIST               {/*Do Nothing*/}

DECLIST : DECLIST DECL          {/*Do Nothing*/}
        | DECL                  {/*Do Nothing*/}
        ;

DECL    : BASIC D1 VARLIST ';'  {/*Do Nothing*/}

D1      :                       {$$ = $<spec>0;};

BASIC   : VOID                  {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(void);           spec->type = strdup(Void);      spec->id = strdup(""); $$ = spec;}
        | CHR                   {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(char);           spec->type = strdup(Char);      spec->id = strdup(""); $$ = spec;} 
        | UCHR                  {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(unsigned char);  spec->type = strdup(Uchar);     spec->id = strdup(""); $$ = spec;}
        | SRT                   {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(short);          spec->type = strdup(Short);     spec->id = strdup(""); $$ = spec;} 
        | USRT                  {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(unsigned short); spec->type = strdup(Ushort);    spec->id = strdup(""); $$ = spec;}  
        | INT                   {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(int);            spec->type = strdup(Int);       spec->id = strdup(""); $$ = spec;}  
        | UINT                  {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(unsigned int);   spec->type = strdup(Uint);      spec->id = strdup(""); $$ = spec;}  
        | LNG                   {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(long);           spec->type = strdup(Long);      spec->id = strdup(""); $$ = spec;}  
        | ULNG                  {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(unsigned long);  spec->type = strdup(Ulong);     spec->id = strdup(""); $$ = spec;}  
        | FLT                   {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(float);          spec->type = strdup(Float);     spec->id = strdup(""); $$ = spec;}  
        | DBL                   {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(double);         spec->type = strdup(Double);    spec->id = strdup(""); $$ = spec;}  
        ;

VARLIST : VARLIST ',' V0 VAR    {/*Do Nothing*/}
        | VAR                   {$$ = $1;};
        ;

VAR     : '*' V1 VAR            {$$ = $3;}
        | ID V2 DIM             {
                                    $$ = $3;
                                    //Save to symbol table and type table

                                        // Don't do anything as a duplicate variable has been found
                                    if(STsearch(&symbolTable, $$->id) == -1){
                                        int type_index = TTsearch(&typeTable,$$->type);
                                        if(type_index == -1) { TTstore(&typeTable, $$->width, $$->type); type_index = typeTable.size-1;}
                                        STstore(&symbolTable, $$->id, type_index);
                                        int padding = (4 - typeTable.table[type_index].width%4);
                                        padding = (padding == 4) ? 0 : padding;
                                        global_width = global_width + typeTable.table[type_index].width + padding;
                                    }
                                }
        ;

DIM     : '[' NUM ']' V3 DIM    {
                                    type_spec *spec, *return_spec;
                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                    spec = $5;
                                    char* type = strdup(spec->type);
                                    char* id = strdup(spec->type);
                                    int size = spec->width*$2;
                                    char num_str[32];
                                    sprintf(num_str, "%u", $2);
                                    type = strCat(strCat(strCat(strCat("array(", num_str), ","), type), ")");   //"array(" + "size*width" + "," + "old_type" + ")"
                                    return_spec->type = type;
                                    return_spec->width = size;
                                    return_spec->id = strdup(spec->id);
                                    $$ = return_spec;

                                    //Store in typeTable
                                    TTstore(&typeTable, $$->width, $$->type);
                                }
        | V4                    {$$ = $1;} 
        ;

V0      :                       {$$ = $<spec>-2;};

V1      :                       {
                                    type_spec *spec, *return_spec;
                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                    spec = $<spec>-1;
                                    char* type = strdup(spec->type);
                                    type = strCat(strCat("pointer(", type), ")");   //"pointer(" + "old_type" + ")"
                                    return_spec->type = type;
                                    return_spec->width = sizeof(int*);
                                    $$ = return_spec;

                                    //Store in typeTable
                                    TTstore(&typeTable, $$->width, $$->type);
                                };

V2      :                       {
                                    type_spec *spec, *return_spec;
                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                    spec = $<spec>-1;
                                    return_spec->width = spec->width;
                                    return_spec->type = spec->type;
                                    return_spec->id = $<id>0;
                                    $$ = return_spec;
                                };

V3      :                       {$$ = $<spec>-3;}

V4      :                       {$$ = $<spec>0;}


%%

void yyerror(char* msg){
    fprintf(stderr, "*** Error: %s\n", msg);
}
