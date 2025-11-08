%{
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #define SIZE 4096

    char* Int    =          "int";
    char* Long   =          "long";
    char* Float  =          "float";
    char* Double =          "double";
    char* Struct =          "struct";

    char* i      =          "int";
    char* l      =          "lng";
    char* f      =          "flt";
    char* d      =          "dbl";

    char* I      =          "INT";
    char* L      =          "LONG";
    char* F      =          "FLOAT";
    char* D      =          "DOUBLE";
    char* S      =          "STRUCT";
    char* A      =          "ARRAY"; 

    const int ADDR_INTCONST = 0;
    const int ADDR_FLTCONST = 1;
    const int ADDR_TEMP     = 2;
    const int ADDR_OFFSET   = 3;
    const int ADDR_TOFFSET  = 4;

    int yylex();
    void yyerror(char*);
    int global_width[SIZE] = {0};
    int global_n_struct = 0;
    int global_n_temp = 1;

    typedef struct  tt_tuple {
        char* category;
        int dimension;
        int type_index;
        int width;
        char* type;
        char* name;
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
    ST symbolTable[SIZE] = {0};

    typedef struct type_spec {
        char* category;
        int width;
        int st_id;
        int reference;
        char* type;
        char* struct_name;
        char* id;
    } type_spec;

    typedef struct addr {
        int category;
        union value{
            int ival;
            double dval;
        } value;
        int reference;

    } addr;

    void STstore(ST* table, char* id, int type_index, int st_id);
    int STsearch(ST* table, char* id);
    void STprint(ST* STtable, TT* TTtable);
    void TTstore(TT* table, tt_tuple tuple);
    int TTsearch(TT* table, char* type);
    void TTupdateWidth(TT* table, char* type, int width);
    int TTsearchByStruct(TT* table, char* struct_name);
    void TTprint(TT* table);

    char* strCat(char* a, char* b);

    int handleLoad(addr* source);
    int handleTypeConversion(addr* target, addr* source);
    int handleEvaluation(addr* target, addr* source, char operation);
    void handleAssign(addr* target, addr* source);

%}

%union {
    char* id;
    char* type;
    int intconst;
    double fltconst;
    struct type_spec* spec;
    struct addr* addr;
}

%token<id> ID
%token<intconst> INTCONST
%token<fltconst> FLTCONST
%token<type> VOID INT LNG FLT DBL STRCT
%type<spec> PROG DECLIST DECL BASIC VARLIST VAR DIM V0 V2 V3 V4 D0 D1 D2 D3 D4 P0 P1
%type<intconst> S1 S2
%type<addr> STMT ASGN EXPR TERM FACTOR ITEM SMPLITEM AREF E0
%start PROG


%%


PROG    : P0 DECLIST P1 STMTLIST                                {$$ = $2;}

P0      :                                                       {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->st_id = 0; $$ = spec;}

P1      :                                                       {
                                                                    printf("+++ All declarations read\n");
                                                                    TTprint(&typeTable);
                                                                    printf("\n");
                                                                    for(int i = 0; i <= global_n_struct; i++){
                                                                        STprint(&symbolTable[i], &typeTable);
                                                                    }
                                                                }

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
                                                                    char* name = strdup($<id>-1);
                                                                    TTstore(&typeTable, (tt_tuple){S, 0, global_n_struct, 0, type, name});

                                                                    int type_index = TTsearchByStruct(&typeTable, $<id>-1);
                                                                    symbolTable[global_n_struct].type_index = type_index;
                                                                    
                                                                };

D2      :                                                       {
                                                                    type_spec* spec = $<spec>-2;
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));

                                                                    char st_id[32];
                                                                    sprintf(st_id, "%d", spec->st_id);
                                                                    char* type = strCat(strCat(strCat("struct ", $<id>-5), " with symbol table "), st_id);

                                                                    return_spec->category = S;
                                                                    return_spec->width = spec->width;
                                                                    return_spec->st_id = $<spec>-7->st_id;
                                                                    return_spec->type = strdup(type);
                                                                    return_spec->struct_name = $<id>-5;
                                                                    $$ = return_spec;


                                                                };

D3      :                                                       {
                                                                    //int TTsearchByStruct(TT* table, char* struct_name){
                                                                    type_spec* spec = $<spec>-2;
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    char* type = $<id>0;
                                                                    int type_index = TTsearchByStruct(&typeTable, type);
                                                                    if(type_index == -1){printf("Couldn't find struct with name %s\n", type);}
                                                                    else{
                                                                        return_spec->category = S;
                                                                        return_spec->width = typeTable.table[type_index].width;
                                                                        return_spec->type = strdup(typeTable.table[type_index].type);
                                                                        return_spec->st_id = $<spec>-2->st_id;
                                                                        return_spec->struct_name = $<id>0;
                                                                    }
                                                                    $$ = return_spec;

                                                                };

D4      :                                                       {
                                                                    type_spec* spec = $<spec>-1;
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));

                                                                    return_spec->width = spec->width;
                                                                    return_spec->st_id = spec->st_id;
                                                                    return_spec->struct_name = spec->struct_name;
                                                                    $$ = return_spec;
                                                                };

BASIC   : INT                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(int);    spec->category = I; spec->type = strdup(Int);       spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | LNG                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(long);   spec->category = L; spec->type = strdup(Long);      spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | FLT                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(float);  spec->category = F; spec->type = strdup(Float);     spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
        | DBL                                                   {int st_id = $<spec>0->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(double); spec->category = D; spec->type = strdup(Double);    spec->id = strdup(""); spec->st_id = st_id; $$ = spec;}  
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

VAR     : ID V2 DIM                                             {
                                                                    $$ = $3;

                                                                    //Save to symbol table and type table
                                                                    int type_index = TTsearch(&typeTable,$$->type);
                                                                    if(type_index == -1) { TTstore(&typeTable, (tt_tuple){A, 0, 0, $$->width, $$->type, strdup("")}); type_index = typeTable.size-1;}
                                                                    STstore(&symbolTable[$$->st_id], $$->id, type_index, $$->st_id);
                                                                    int padding = (4 - typeTable.table[type_index].width%4);
                                                                    padding = (padding == 4) ? 0 : padding;
                                                                    global_width[$$->st_id] = global_width[$$->st_id] + typeTable.table[type_index].width + padding;
                                                                }
        ;

DIM     : '[' INTCONST ']' V3 DIM                               {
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
                                                                    return_spec->category = A;
                                                                    return_spec->type = type;
                                                                    return_spec->width = size;
                                                                    return_spec->id = id;
                                                                    return_spec->st_id = st_id;
                                                                    return_spec->reference = typeTable.size;
                                                                    $$ = return_spec;

                                                                    //Store in typeTable
                                                                    TTstore(&typeTable, (tt_tuple){$$->category, $<intconst>2, $<spec>5->reference, $$->width, $$->type, strdup("")});

                                                                }
        | V4                                                    {$$ = $1;} 
        ;

V0      :                                                       {$$ = $<spec>-2;};

V2      :                                                       {
                                                                    type_spec *spec, *return_spec;
                                                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    spec = $<spec>-1;
                                                                    return_spec->width = spec->width;
                                                                    return_spec->type = spec->type;
                                                                    return_spec->id = $<id>0;
                                                                    return_spec->category = spec->category;
                                                                    return_spec->st_id = spec->st_id;
                                                                    return_spec->struct_name = spec->struct_name;
                                                                    $$ = return_spec;
                                                                };

V3      :                                                       {$$ = $<spec>-3;}

V4      :                                                       {
                                                                    $$ = $<spec>0;
                                                                    if($$->category == I) $$->reference = 0;
                                                                    else if($$->category == L) $$->reference = 1;
                                                                    else if($$->category == F) $$->reference = 2;
                                                                    else if($$->category == D) $$->reference = 3;
                                                                    else if($$->category == S){
                                                                        $$->reference = TTsearchByStruct(&typeTable, $<spec>0->struct_name);
                                                                    }
                                                                }

STMTLIST: STMTLIST STMT                                         {}
        |                                                       {}
        ;

STMT    : ASGN                                                  {printf("\n");}

ASGN    : ITEM '=' EXPR E0 ';'                                  {
                                                                    handleAssign($<addr>1, $<addr>4);
                                                                }

E0      :                                                       {
                                                                    //This Marker handles possible type conversion

                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    int temp_conv = -1;
                                                                    if($<addr>-2->reference != $<addr>0->reference){
                                                                        temp_conv = handleTypeConversion($<addr>-2, $<addr>0);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = $<addr>-2->reference;
                                                                    }

                                                                    if(temp_conv == -1){
                                                                        return_addr = $<addr>0;
                                                                    }
                                                                    $$ = return_addr;
                                                                }

EXPR    : EXPR '+' TERM                                         {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if($<addr>1->reference != $<addr>3->reference){
                                                                        temp_conv = handleTypeConversion($<addr>1, $<addr>3);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = $<addr>1->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation($<addr>1, (temp_conv == -1) ? $<addr>3 : return_addr, '+');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = $<addr>1->reference;

                                                                    $$ = return_addr;

                                                                }
        | EXPR '-' TERM                                         {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if($<addr>1->reference != $<addr>3->reference){
                                                                        temp_conv = handleTypeConversion($<addr>1, $<addr>3);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = $<addr>1->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation($<addr>1, (temp_conv == -1) ? $<addr>3 : return_addr, '-');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = $<addr>1->reference;

                                                                    $$ = return_addr;

                                                                }
        | TERM                                                  {$$ = $<addr>1;}
        ;

TERM    : TERM '*' FACTOR                                       {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if($<addr>1->reference != $<addr>3->reference){
                                                                        temp_conv = handleTypeConversion($<addr>1, $<addr>3);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = $<addr>1->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation($<addr>1, (temp_conv == -1) ? $<addr>3 : return_addr, '*');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = $<addr>1->reference;

                                                                    $$ = return_addr;

                                                                }
        | TERM '/' FACTOR                                       {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if($<addr>1->reference != $<addr>3->reference){
                                                                        temp_conv = handleTypeConversion($<addr>1, $<addr>3);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = $<addr>1->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation($<addr>1, (temp_conv == -1) ? $<addr>3 : return_addr, '/');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = $<addr>1->reference;

                                                                    $$ = return_addr;

                                                                }
        | TERM '%' FACTOR                                       {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if($<addr>1->reference != $<addr>3->reference){
                                                                        temp_conv = handleTypeConversion($<addr>1, $<addr>3);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = $<addr>1->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation($<addr>1, (temp_conv == -1) ? $<addr>3 : return_addr, '%');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = $<addr>1->reference;

                                                                    $$ = return_addr;

                                                                }
        | FACTOR                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible load
                                                                    int temp_load = -1;
                                                                    int category = $<addr>1->category;
                                                                    if(category == ADDR_OFFSET || category == ADDR_TOFFSET){
                                                                        temp_load = handleLoad($<addr>1);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_load;
                                                                        return_addr->reference = $<addr>1->reference;
                                                                    }
                                                                    else {
                                                                        return_addr = $<addr>1;
                                                                    }
                                                                    $$ = return_addr;
                                                                }
        ;

FACTOR  : INTCONST                                              {

                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    return_addr->category = ADDR_INTCONST;
                                                                    return_addr->value.ival = $<intconst>1;
                                                                    return_addr->reference = 0;

                                                                    $$ = return_addr;

                                                                }
        | FLTCONST                                              {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    return_addr->category = ADDR_FLTCONST;
                                                                    return_addr->value.dval = $<fltconst>1;
                                                                    return_addr->reference = 3;

                                                                    $$ = return_addr;

                                                                }
        | ITEM                                                  {$$ = $<addr>1;}
        ;
        | '(' EXPR ')'                                          {$$ = $<addr>2;}
        ;


ITEM    : S1 SMPLITEM                                           {$$ = $<addr>2;}
        | ITEM '.' S2 SMPLITEM                                  {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    int temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    int offset_item = $<addr>1->value.ival;
                                                                    int offset_smplitem = $<addr>4->value.ival;
                                                                    if($<addr>4->category == ADDR_TOFFSET){
                                                                        if($<addr>1->category == ADDR_TOFFSET){
                                                                            printf("[int] t%-4d= t%d + t%d\n", temp, $<addr>1->value.ival, $<addr>4->value.ival);
                                                                        }else if($<addr>1->category == ADDR_OFFSET){
                                                                            printf("[int] t%-4d= %d + t%d\n", temp, $<addr>1->value.ival, $<addr>4->value.ival);
                                                                        }
                                                                    }else if($<addr>4->category == ADDR_OFFSET){
                                                                        if($<addr>1->category == ADDR_TOFFSET){
                                                                            printf("[int] t%-4d= t%d + %d\n", temp, $<addr>1->value.ival, $<addr>4->value.ival);
                                                                        }else if($<addr>1->category == ADDR_OFFSET){
                                                                            printf("[int] t%-4d= %d + t%d\n", temp, $<addr>1->value.ival, $<addr>4->value.ival);
                                                                        }
                                                                    }

                                                                    return_addr->category = ADDR_TOFFSET;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = $<addr>4->reference;
                                                                    $$ = return_addr;
                                                                }
        ;


S1      :                                                       {$$ = 0;}

S2      :                                                       {
                                                                    addr* prev_addr = $<addr>-1;

                                                                    char* category = typeTable.table[prev_addr->reference].category;
                                                                    int type_index = prev_addr->reference;
                                                                    if(category != S){
                                                                        yyerror("Not a structure element\n");
                                                                    }
                                                                    $$ = type_index;
                                                                }


SMPLITEM: ID                                                    {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));
                                                                    int search_st_id = typeTable.table[$<intconst>0].type_index;

                                                                    return_addr->category = ADDR_OFFSET;
                                                                    int st_ref = STsearch(&symbolTable[search_st_id], $<id>1);
                                                                    return_addr->value.ival = symbolTable[search_st_id].table[st_ref].offset; 
                                                                    return_addr->reference = symbolTable[search_st_id].table[st_ref].type_index;

                                                                    $$ = return_addr;
                                                                }
        | AREF                                                  {$$ = $<addr>1;}
        ;

AREF    : AREF '[' EXPR ']'                                     {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    int type_index = $<addr>1->reference;

                                                                    char* category = typeTable.table[$<addr>3->reference].category;
                                                                    int temp_conv = -1;
                                                                    if(category != I){
                                                                        temp_conv = handleTypeConversion(&(addr){ADDR_TEMP, -1, 0}, $<addr>3);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = 0;
                                                                    }

                                                                    // Handle instruction for finding address starting from base index;
                                                                    int width = typeTable.table[typeTable.table[type_index].type_index].width;
                                                                    int temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    if(temp_conv != -1){
                                                                        printf("[int] t%-4d= %d * t%d\n", temp, width, temp_conv);
                                                                    }else{
                                                                        printf("[int] t%-4d= %d * %d\n", temp, width, $<addr>3->value.ival);
                                                                    }

                                                                    // Handle instruction for finding the offset of the address
                                                                    int offset = $<addr>1->value.ival;
                                                                    temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    printf("[int] t%-4d= t%d + t%d\n", temp, offset, temp-1);

                                                                    return_addr->category = ADDR_TOFFSET;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = typeTable.table[type_index].type_index;
                                                                    $$ = return_addr;

                                                                }
        | ID '[' EXPR ']'                                       {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));
                                                                    int search_st_id = typeTable.table[$<intconst>0].type_index;

                                                                    int st_index = STsearch(&symbolTable[search_st_id], $<id>1);
                                                                    int type_index = symbolTable[search_st_id].table[st_index].type_index;

                                                                    if(typeTable.table[type_index].category != A){
                                                                        yyerror("Variable is not an array\n");
                                                                    }

                                                                    char* category = typeTable.table[$<addr>3->reference].category;
                                                                    int temp_conv = -1;
                                                                    if(category != I){
                                                                        temp_conv = handleTypeConversion(&(addr){ADDR_TEMP, -1, 0}, $<addr>3);
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = 0;
                                                                    }

                                                                    // Handle instruction for finding address starting from base index;
                                                                    int width = typeTable.table[typeTable.table[type_index].type_index].width;
                                                                    int temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    if(temp_conv != -1){
                                                                        printf("[int] t%-4d= %d * t%d\n", temp, width, temp_conv);
                                                                    }else{
                                                                        printf("[int] t%-4d= %d * %d\n", temp, width, $<addr>3->value.ival);
                                                                    }

                                                                    // Handle instruction for doing the offset calculation of the array
                                                                    int offset = symbolTable[search_st_id].table[st_index].offset;
                                                                    temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    printf("[int] t%-4d= %d + t%d\n", temp, offset, temp-1);

                                                                    

                                                                    return_addr->category = ADDR_TOFFSET;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = typeTable.table[type_index].type_index;

                                                                    $$ = return_addr;

                                                                }
        ;

%%

void yyerror(char* msg){
    fprintf(stderr, "*** Error: %s\n", msg);
}
