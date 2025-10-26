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
    char* Struct =          "struct";

    int yylex();
    void yyerror(char*);
    int global_width[SIZE] = {0};
    int global_n_struct = 0;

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
        int type_index;
        int size;
    } ST;
    ST struct_symbolTable[SIZE] = {0};
    ST symbolTable = {{}, 0};

    typedef struct type_spec {
        int width;
        int st_id;
        char* type;
        char* id;
    } type_spec;

    void STstore(ST* table, char* id, int type_index, int st_id);
    int STsearch(ST* table, char* id);
    void TTstore(TT* table, int width, char* type);
    int TTsearch(TT* table, char* type);
    void TTupdateWidth(TT* table, char* type, int width);
    int TTsearchByStruct(TT* table, char* struct_name);
    char* strCat(char* a, char* b);

%}

%union {
    char* id;
    char* type;
    unsigned size;
    struct type_spec* spec;
}

%token<id> ID
%token<size> NUM
%token<type> VOID UCHR CHR SRT USRT INT UINT LNG ULNG FLT DBL STRCT
%type<spec> PROG DECLIST DECL BASIC VARLIST VAR DIM V0 V1 V2 V3 V4 D0 D1 D2 D3 D4 P0
%start PROG


%%


PROG    : P0 DECLIST                                            {$$ = $2;}

P0      :                                                       {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->st_id = 0; $$ = spec;}

DECLIST : DECLIST D4 DECL                                       {
                                                                    int padding1 = (4 - $1->width%4);
                                                                    padding1 = (padding1 == 4) ? 0 : padding1;
                                                                    int padding2 = (4 - $3->width%4);
                                                                    padding2 = (padding2 == 4) ? 0 : padding2;
                                                                    $$->width = $1->width + $3->width + padding1 + padding2;
                                                                }
        | DECL                                                  {$$->width = $1->width;}
        ;

DECL    : BASIC D0 VARLIST ';'                                  {$$->width = $3->width;}
        | STRCT ID '{' D1 DECLIST '}' W1 ';'                    {
                                                                    $$->width = $5->width;
                                                                }
        | STRCT ID '{' D1 DECLIST '}' W1 D2 VARLIST ';'         {
                                                                    $$->width = $9->width;
                                                                }
        | STRCT ID D3 VARLIST ';'                               {
                                                                    $$->width = $4->width;
                                                                }
        ;

W1      :                                                       {
                                                                    int width = $<spec>-1->width;
                                                                    char* struct_name = strdup($<id>-4);
                                                                    TTupdateWidth(&typeTable, struct_name, width);
                                                                }

D0      :                                                       {
                                                                    $$ = $<spec>0;
                                                                };

D1      :                                                       {

                                                                    type_spec* spec = $<spec>-3;
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));

                                                                    global_n_struct++;

                                                                    return_spec->width = spec->width;
                                                                    return_spec->st_id = global_n_struct;
                                                                    $$ = return_spec;

                                                                    //Store in typeTable the newly declared structure
                                                                    char st_id[32];
                                                                    sprintf(st_id, "%d", global_n_struct);
                                                                    char* type = strCat(strCat(strCat("struct ", $<id>-1), " with symbol table "), st_id);
                                                                    TTstore(&typeTable, 0, type);

                                                                    int type_index = TTsearchByStruct(&typeTable, $<id>-1);
                                                                    struct_symbolTable[global_n_struct].type_index = type_index;
                                                                    
                                                                };

D2      :                                                       {
                                                                    type_spec* spec = $<spec>-2;
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));

                                                                    char st_id[32];
                                                                    sprintf(st_id, "%d", spec->st_id);
                                                                    char* type = strCat(strCat(strCat("struct ", $<id>-4), " with symbol table "), st_id);

                                                                    return_spec->width = spec->width;
                                                                    return_spec->st_id = $<spec>-7->st_id;
                                                                    return_spec->type = strdup(type);
                                                                    $$ = return_spec;

                                                                    //Store in typeTable the newly declared structure
                                                                    TTstore(&typeTable, 0, type);

                                                                };

D3      :                                                       {
                                                                    //int TTsearchByStruct(TT* table, char* struct_name){
                                                                    type_spec* spec = $<spec>-2;
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    char* type = $<id>0;
                                                                    int type_index = TTsearchByStruct(&typeTable, type);
                                                                    if(type_index == -1){printf("Couldn't find struct with name %s\n", type);}
                                                                    else{
                                                                        return_spec->width = typeTable.table[type_index].width;
                                                                        return_spec->type = strdup(typeTable.table[type_index].type);
                                                                        return_spec->st_id = $<spec>-2->st_id;
                                                                    }
                                                                    $$ = return_spec;

                                                                };

D4      :                                                       {
                                                                    type_spec* spec = $<spec>-1;
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));

                                                                    return_spec->width = spec->width;
                                                                    return_spec->st_id = spec->st_id;
                                                                    $$ = return_spec;
                                                                };

BASIC   : VOID                                                  {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(void);           spec->type = strdup(Void);      spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}
        | CHR                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(char);           spec->type = strdup(Char);      spec->id = strdup(""); spec->st_id = st_id; $$ = spec;} 
        | UCHR                                                  {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(unsigned char);  spec->type = strdup(Uchar);     spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}
        | SRT                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(short);          spec->type = strdup(Short);     spec->id = strdup(""); spec->st_id = st_id; $$ = spec;} 
        | USRT                                                  {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(unsigned short); spec->type = strdup(Ushort);    spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | INT                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(int);            spec->type = strdup(Int);       spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | UINT                                                  {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(unsigned int);   spec->type = strdup(Uint);      spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | LNG                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(long);           spec->type = strdup(Long);      spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | ULNG                                                  {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(unsigned long);  spec->type = strdup(Ulong);     spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | FLT                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(float);          spec->type = strdup(Float);     spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | DBL                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(double);         spec->type = strdup(Double);    spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        ;

VARLIST : VARLIST ',' V0 VAR                                    {
                                                                    int padding1 = (4 - $1->width%4);
                                                                    padding1 = (padding1 == 4) ? 0 : padding1;
                                                                    int padding2 = (4 - $4->width%4);
                                                                    padding2 = (padding2 == 4) ? 0 : padding2;
                                                                    $$->width = $1->width + $4->width + padding1 + padding2;
                                                                }
        | VAR                                                   {$$ = $1;};
        ;

VAR     : '*' V1 VAR                                            {$$ = $3;}
        | ID V2 DIM                                             {
                                                                    $$ = $3;
                                                                    //Save to symbol table and type table

                                                                        // Don't do anything as a duplicate variable has been found
                                                                    if(STsearch(&symbolTable, $$->id) == -1){
                                                                        int type_index = TTsearch(&typeTable,$$->type);
                                                                        if(type_index == -1) { TTstore(&typeTable, $$->width, $$->type); type_index = typeTable.size-1;}
                                                                        if($$->st_id == 0) STstore(&symbolTable, $$->id, type_index, $$->st_id);
                                                                        else{
                                                                            STstore(&struct_symbolTable[$$->st_id], $$->id, type_index, $$->st_id);
                                                                        }
                                                                        int padding = (4 - typeTable.table[type_index].width%4);
                                                                        padding = (padding == 4) ? 0 : padding;
                                                                        global_width[$$->st_id] = global_width[$$->st_id] + typeTable.table[type_index].width + padding;
                                                                    }
                                                                }
        ;

DIM     : '[' NUM ']' V3 DIM                                    {
                                                                    type_spec *spec, *return_spec;
                                                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    spec = $5;
                                                                    char* type = strdup(spec->type);
                                                                    char* id = strdup(spec->id);
                                                                    int size = spec->width*$2;
                                                                    int st_id = spec->st_id;
                                                                    char num_str[32];
                                                                    sprintf(num_str, "%u", $2);
                                                                    type = strCat(strCat(strCat(strCat("array(", num_str), ","), type), ")");   //"array(" + "size*width" + "," + "old_type" + ")"
                                                                    return_spec->type = type;
                                                                    return_spec->width = size;
                                                                    return_spec->id = id;
                                                                    return_spec->st_id = st_id;
                                                                    $$ = return_spec;

                                                                    //Store in typeTable
                                                                    TTstore(&typeTable, $$->width, $$->type);
                                                                }
        | V4                                                    {$$ = $1;} 
        ;

V0      :                                                       {$$ = $<spec>-2;};

V1      :                                                       {
                                                                    type_spec *spec, *return_spec;
                                                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    spec = $<spec>-1;
                                                                    char* type = strdup(spec->type);
                                                                    int st_id = spec->st_id;
                                                                    type = strCat(strCat("pointer(", type), ")");   //"pointer(" + "old_type" + ")"
                                                                    return_spec->type = type;
                                                                    return_spec->width = sizeof(int*);
                                                                    return_spec->st_id = st_id;
                                                                    $$ = return_spec;

                                                                    //Store in typeTable
                                                                    TTstore(&typeTable, $$->width, $$->type);
                                                                };

V2      :                                                       {
                                                                    type_spec *spec, *return_spec;
                                                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    spec = $<spec>-1;
                                                                    return_spec->width = spec->width;
                                                                    return_spec->type = spec->type;
                                                                    return_spec->id = $<id>0;
                                                                    return_spec->st_id = spec->st_id;
                                                                    $$ = return_spec;
                                                                };

V3      :                                                       {$$ = $<spec>-3;}

V4      :                                                       {$$ = $<spec>0;}


%%

void yyerror(char* msg){
    fprintf(stderr, "*** Error: %s\n", msg);
}
