#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lex.yy.c"
#include "y.tab.c"


void TTstore(TT* table, tt_tuple tuple){
    // Don't do anything if a duplicate type is found
    if(TTsearch(&typeTable, tuple.type) != -1) return;

    if(table->size == SIZE){
        yyerror("The Type Table is full!!\n");
        return;
    }

    int type_index = tuple.type_index;
    char* t = strdup(tuple.type);
    char* name = tuple.name;
    table->table[table->size] = (tt_tuple){tuple.category, tuple.dimension ,type_index, tuple.width, t, name};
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
        char* cat = table->table[i].category;
        int dim = table->table[i].dimension;
        char* name = table->table[i].name;
        printf("\tType\t%d:\t%6d\t%s\n", i, width, type);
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
    TTstore(table, (tt_tuple){I, 0, 0, sizeof(int), Int, strdup("")});
    TTstore(table, (tt_tuple){L, 0, 0, sizeof(long), Long, strdup("")});
    TTstore(table, (tt_tuple){F, 0, 0, sizeof(float), Float, strdup("")});
    TTstore(table, (tt_tuple){D, 0, 0, sizeof(double), Double, strdup("")});
}

char* strCat(char* a, char* b){
    char* c = (char*)malloc(sizeof(char)*(strlen(a) + strlen(b) + 1));
    c = strcpy(c, a);
    c = strcat(c, b);
    return c;
}
void STstore(ST* table, char* id, int type_index, int st_id){
    // Don't do anything if a duplicate variable is found
    if(STsearch(&table[st_id], id) != -1) return;

    if(table->size == SIZE){
        yyerror("The Symbol Table is full!\n");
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
        printf("+++ Symbol Table [main]\n");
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

list* merge(list* l1, list* l2){
    list* l = (list*)malloc(sizeof(list));
    l->size = 0;
    if(l1 != NULL){
        for(int i = 0; i < l1->size; i++){
            l->element[l->size++] = l1->element[i];
        }
    }
    if(l2 != NULL){
        for(int i = 0; i < l2->size; i++){
            l->element[l->size++] = l2->element[i];
        }
    }
    return l;
}
void backpatch(list* l1, int instr_addr){
    if(l1 == 0) return;
    prog_instr[instr_addr].leader = 1;
    for(int i = 0; i < l1->size; i++){
        char* instr = (char*)malloc(sizeof(char)*101);
        sprintf(instr, "%s%d\n", prog_instr[l1->element[i]].instr, instr_addr);
        strcpy(prog_instr[l1->element[i]].instr, instr);
        free(instr);
    }
}
list* makelist(int instr_addr){
    list* l = (list*)malloc(sizeof(list));
    l->size = 0;
    l->element[l->size++] = instr_addr;
    return l;
}

int handleLoad(addr* source){
    int temp = global_n_temp;
    global_n_temp++;

    int ref = source->reference;

    char* type = typeTable.table[ref].category;
    if(type == I) type = i;
    else if(type == L) type = l;
    else if(type == F) type = f;
    else if(type == D) type = d;
    else{
        yyerror("r-type not a valid type\n");
    }

    int offset = source->value.ival;
    int width = typeTable.table[ref].width;

    sprintf(prog_instr[global_n_instr++].instr, "[%s] t%-4d= MEM(%d,%d)\n", type, temp, offset, width);

    return temp;
}

int handleTypeConversion(addr* target, addr* source){
    int temp = global_n_temp;
    global_n_temp++;

    int l_ref = target->reference;
    int r_ref = source->reference;

    char* l_type = typeTable.table[l_ref].category;
    if(l_type == I) l_type = i;
    else if(l_type == L) l_type = l;
    else if(l_type == F) l_type = f;
    else if(l_type == D) l_type = d;
    else{
        yyerror("l-type not a valid type\n");
    }

    char* r_type = typeTable.table[r_ref].category;
    if(r_type == I) r_type = i;
    else if(r_type == L) r_type = l;
    else if(r_type == F) r_type = f;
    else if(r_type == D) r_type = d;
    else{
        yyerror("r-type not a valid type\n");
    }

    if(r_type == d || r_type == f){
        if(source->category == ADDR_TEMP || source->category == ADDR_TOFFSET){
            int source_temp = source->value.ival;
            sprintf(prog_instr[global_n_instr++].instr, "[%s] t%-4d= (%s2%s)t%d\n", l_type, temp, r_type, l_type, source_temp);
        }else{
            sprintf(prog_instr[global_n_instr++].instr, "[%s] t%-4d= (%s2%s)%lf\n", l_type, temp, r_type, l_type, source->value.dval);
        }
    }else if(r_type == i || r_type == l){
        if(source->category == ADDR_TEMP || source->category == ADDR_TOFFSET){
            int source_temp = source->value.ival;
            sprintf(prog_instr[global_n_instr++].instr, "[%s] t%-4d= (%s2%s)t%d\n", l_type, temp, r_type, l_type, source_temp);
        }else{
            sprintf(prog_instr[global_n_instr++].instr, "[%s] t%-4d= (%s2%s)%ld\n", l_type, temp, r_type, l_type, (long)source->value.ival);
        }
    }else {
        yyerror("Error in conversion");
    }

    return temp;
}

int handleEvaluation(addr* target, addr* source, char operation){
    int temp = global_n_temp;
    global_n_temp++;
    int op = operation;

    int ref = target->reference;
    char* type = typeTable.table[ref].category;
    if(type == I) type = i;
    else if(type == L) type = l;
    else if(type == F) type = f;
    else if(type == D) type = d;
    else{
        yyerror("r-type not a valid type\n");
    }

    if(target->category == ADDR_TEMP){
        if(source->category == ADDR_INTCONST){
            sprintf(prog_instr[global_n_instr++].instr, "[%s] t%-4d= t%d %c %d\n", type, temp, target->value.ival, op, source->value.ival);
        }
        else if(source->category == ADDR_FLTCONST){
            sprintf(prog_instr[global_n_instr++].instr, "[%s] t%-4d= t%d %c %lf\n", type, temp, target->value.ival, op, source->value.dval);
        }
        else if(source->category == ADDR_TEMP){
            sprintf(prog_instr[global_n_instr++].instr, "[%s] t%-4d= t%d %c t%d\n", type, temp, target->value.ival, op, source->value.ival);
        }
    }

    return temp;
}


void handleAssign(addr* target, addr* source){
    int l_ref = target->reference;
    char* l_type = typeTable.table[l_ref].category;
    if(l_type == I) l_type = i;
    else if(l_type == L) l_type = l;
    else if(l_type == F) l_type = f;
    else if(l_type == D) l_type = d;
    else{
        yyerror("l-type not a valid type\n");
    }
    char* category = typeTable.table[target->reference].category;
    if(category == I || category == L || category == F || category == D){

        char target_offset[100];
        char rhs[100];
        int width = typeTable.table[target->reference].width;

        if (target->category == ADDR_TOFFSET) sprintf(target_offset, "t%d", target->value.ival);
        else sprintf(target_offset, "%d", target->value.ival);

        if(source->category == ADDR_TEMP) sprintf(rhs, "t%d", source->value.ival); 
        else if(source->category == ADDR_INTCONST) sprintf(rhs, "%d", source->value.ival); 
        else if(source->category == ADDR_FLTCONST) sprintf(rhs, "%lf", source->value.dval); 
        else if(source->category == ADDR_OFFSET) sprintf(rhs, "MEM(%d,%d)", source->value.ival, typeTable.table[source->reference].width); 

        sprintf(prog_instr[global_n_instr++].instr, "[%s] MEM(%s,%d) = %s\n", l_type, target_offset, width, rhs);

    }else{
        yyerror("invalid type of l-value\n");
    }
}

int main(int argc, char *argv[]){
    TTinit(&typeTable);
    if (argc > 1) yyin = (FILE *)fopen(argv[1],"r");
    yyparse();
    
    //Print instructions
    for(int i = 0; i < global_n_instr; i++){
        if(prog_instr[i].leader) printf("\n");
        printf("%-4d : %s", i, prog_instr[i].instr);
    }

    fclose(yyin);
    exit(0);
}
