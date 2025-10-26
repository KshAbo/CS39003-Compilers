#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lex.yy.c"
#include "y.tab.c"



void TTstore(TT* table, int width, char* type){
    // Don't do anything if a duplicate type is found
    if(TTsearch(&typeTable, type) != -1) return;

    if(table->size == SIZE){
        yyerror("The Type Table is full!!\n");
        return;
    }

    //int type_index;
    //int width;
    //char* type;
    int type_index = table->size;
    char* t = strdup(type);
    table->table[table->size] = (tt_tuple){type_index, width, t};
    table->size++;
}
int TTsearch(TT* table, char* type){
    for(int i = 0; i < table->size; i++){
        if (strcmp(table->table[i].type, type) == 0) {
            return i;
        }
    }
    return -1;
}
void TTprint(TT* table){
    int n_types = table->size;
    printf("+++ %d Types\n", n_types);
    for(int i = 0; i < table->size; i++){
        int width = table->table[i].width;
        int type_index = table->table[i].type_index;
        char* type = table->table[i].type;
        printf("\tType\t%d:\t\t%d\t%s\n", type_index, width, type);
    }

}
char* TTsearchStructName(TT* table, int type_index){
    char* type = strdup(table->table[type_index].type);
    char* start = type;
    while(*start != ' ' && *start != '\0') start++;
    start++;

    char* end = start;
    while(*end != ' ' && *end != '\0') end++;

    char* return_val = (char*)malloc(sizeof(char)*(end - start + 1));
    int i = 0;
    while(start != end){
        *(return_val + i) = *start;
        i++;
        start++;
    }
    *(return_val + i) = '\0';
    return return_val;
}
//Method for searching a struct given the name of the struct in the typeTable, where the type is for example: "struct stud with symbol table 1", so here, given struct name is 'stud'
int TTsearchByStruct(TT* table, char* struct_name){
    for(int i = 0; i < table->size; i++){
        char* type = strdup(table->table[i].type);

        char* start = type;
        while(*start != ' ' && *start != '\0') start++;
        if(*start == '\0') continue;
        start++;

        char* end = start;
        while(*end != ' ' && *end != '\0') end++;
        if(*end == '\0') continue;

        // String matching
        while(start != end){
            if(*start == *struct_name){
                start++;
                struct_name++;
            }else{
                break;
            }
        }
        if(*start == ' ' && *struct_name == '\0') return i;
    }
    return -1;
}
void TTupdateWidth(TT* table, char* type, int width){
    int index = TTsearchByStruct(table, type);
    if(index == -1) {printf("Couldn't find struct in typeTable\n");return;}

    table->table[index].width = width;
}

void TTinit(TT* table){
    TTstore(table, sizeof(void), Void);
    TTstore(table, sizeof(unsigned char), Uchar);
    TTstore(table, sizeof(char), Char);
    TTstore(table, sizeof(unsigned short), Ushort);
    TTstore(table, sizeof(short), Short);
    TTstore(table, sizeof(unsigned long), Ulong);
    TTstore(table, sizeof(long), Long);
    TTstore(table, sizeof(int), Uint);
    TTstore(table, sizeof(int), Int);
    TTstore(table, sizeof(float), Float);
    TTstore(table, sizeof(double), Double);
}

char* strCat(char* a, char* b){
    char* c = (char*)malloc(sizeof(char)*(strlen(a) + strlen(b) + 1));
    c = strcpy(c, a);
    c = strcat(c, b);
    return c;
}
void STstore(ST* table, char* id, int type_index, int st_id){
    // Don't do anything if a duplicate variable is found
    if(STsearch(&symbolTable, id) != -1) return;

    if(table->size == SIZE){
        yyerror("The Symbol Talbe is full!\n");
        return;
    }

    //char* name;
    //int offset;
    //int type_index; 
    int offset = global_width[st_id];
    char* name = strdup(id);
    table->table[table->size] = (st_tuple){name, global_width[st_id], type_index};
    table->size++;
}
int STsearch(ST* table, char* id){
    for(int i = 0; i < table->size; i++){
        if (strcmp(table->table[i].name, id) == 0){
            return i;
        }
    }
    return -1;
}
void STprint(ST* STtable, TT* TTtable){
    int type_index = STtable->type_index;
    if(type_index == 0){
        printf("+++ Symbol Table 0 [main]\n");
    }else{
        char* struct_name = TTsearchStructName(TTtable, type_index);
        printf("+++ Symbol Table [struct %s]\n", struct_name);
    }
    int total_width = 0;
    for(int i = 0; i < STtable->size; i++){
        int type_index = STtable->table[i].type_index;
        char* id = STtable->table[i].name;
        char* type = TTtable->table[type_index].type;
        int offset = STtable->table[i].offset;
        int width = TTtable->table[type_index].width-1;
        if(i == STtable->size-1) total_width = offset+width;
        printf("\t%-20s\t\t%5d - %-5d\t\t\ttype = \t%d = %s\n", id, offset, offset+width, type_index, type);
    }
    int padding = (4 - total_width%4);
    padding = (padding == 4) ? 0 : padding;
    total_width += padding;
    printf("Total width = %d\n\n", total_width);
}

int main(int argc, char *argv[]){
    TTinit(&typeTable);
    if (argc > 1) yyin = (FILE *)fopen(argv[1],"r");
    yyparse();
    printf("+++ All declarations read\n");
    TTprint(&typeTable);
    printf("\n");
    STprint(&symbolTable, &typeTable);
    for(int i = 1; i <= global_n_struct; i++){
        STprint(&struct_symbolTable[i], &typeTable);
    }
    fclose(yyin);
    exit(0);
}
