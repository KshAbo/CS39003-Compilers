#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lex.yy.c"
#include "y.tab.c"


char* strCat(char* a, char* b){
    char* c = (char*)malloc(sizeof(char)*(strlen(a) + strlen(b) + 1));
    c = strcpy(c, a);
    c = strcat(c, b);
    return c;
}
void STstore(ST* table, char* id, int type_index){
    // Don't do anything if a duplicate variable is found
    if(STsearch(&symbolTable, id) != -1) return;

    if(table->size == SIZE){
        printf("The Symbol Talbe is full!\n");
        return;
    }

    //char* name;
    //int offset;
    //int type_index; 
    int offset = global_width;
    char* name = strdup(id);
    table->table[table->size] = (st_tuple){name, global_width, type_index};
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
    printf("+++ Symbol Table\n");
    for(int i = 0; i < STtable->size; i++){
        int type_index = STtable->table[i].type_index;
        char* id = STtable->table[i].name;
        char* type = TTtable->table[type_index].type;
        int offset = STtable->table[i].offset;
        int width = TTtable->table[type_index].width-1;
        printf("\t%s\t\t%5d - %-5d\t\t\ttype = \t%d = %s\n", id, offset, offset+width, type_index, type);
    }
}

void TTstore(TT* table, int width, char* type){
    // Don't do anything if a duplicate type is found
    if(TTsearch(&typeTable, type) != -1) return;

    if(table->size == SIZE){
        printf("The Type Table is full!!\n");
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

int main(int argc, char *argv[]){
    TTinit(&typeTable);
    if (argc > 1) yyin = (FILE *)fopen(argv[1],"r");
    yyparse();
    printf("+++ All declarations read\n");
    TTprint(&typeTable);
    printf("\n");
    STprint(&symbolTable, &typeTable);
    fclose(yyin);
    exit(0);
}
