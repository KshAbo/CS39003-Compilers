#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lex.yy.c"
#include "y.tab.c"

int STindex(char* name){
    int i = 0;
    for(i = 0; i < nstentry; i++)
        if(!strcmp(name, ST[i].name)) return i;
    return -1;
}

char* STload(char* name){
    int i = 0;
    i = STindex(name);
    char errmsg[1024];

    if(i == -1){
        sprintf(errmsg, "Undefined string %s", name);
        yyerror(errmsg);
        char* c = (char*)malloc(sizeof(char)*1);
        c[0] = '\0';
        return c;
    }
    return ST[i].value;
}

void STstore(char* name, char* value){
    int i = 0;
    i = STindex(name);

    if(i == -1){
        i = nstentry;
        ST[i].name = strdup(name);
        ++nstentry;
    }
    ST[i].value = value;
}

char* strCat(char* a, char* b){
    char* c = (char*)malloc(sizeof(char)*(strlen(a) + strlen(b) + 1));
    c = strcpy(c, a);
    c = strcat(c, b);
    return c;
}

char* strSub(char* a, char* b){
    char* c = (char*)malloc(sizeof(char)*(strlen(a) + strlen(b) + 1));
    char* i = c;
    char* ia = a;
    char* ib = b;
    while(*ia != '\0' && *ib != '\0'){
        while(*ib != *ia && *ia != '\0') {*i = *ia; i++; ia++;}
        if(*ia == '\0'){
            *i = *ia;
            break;
        }else{
            ia++;
            ib++;
        }
    }
    if(*ib == '\0'){
        while(*ia != '\0'){
            *i = *ia;
            i++;
            ia++;
        }
        *i = *ia;
        i++;
        ia++;
    }
    return c;
}

char* strRange(char* a, range* r){
    int length = strlen(a);
    char* c = (char*)malloc(sizeof(char)*(length+1));
    char errmsg[1024];
    switch (r->mode)
    {
        case REQ:
            if(length-1 >= r->range1 && r->range1 >= 0){
                c[0] = a[r->range1];
                c[1] = '\0';
            }
            break;
        case RBW:
            if(!(length-1 >= r->range1 && r->range1 >= 0)){
                sprintf(errmsg, "Invalid range [%d, %d] for string %s\n", r->range1, r->range2, a);
                yyerror(errmsg);
                strcpy(c, a);
            }
            if(!(length-1 >= r->range2 && r->range2 >= 0)){
                sprintf(errmsg, "Invalid range [%d, %d] for string %s\n", r->range1, r->range2, a);
                yyerror(errmsg);
                strcpy(c, a);
            }
            if(!(length-1 >= r->range2 && r->range2 >= 0)){
                sprintf(errmsg, "Invalid range [%d, %d] for string %s\n", r->range1, r->range2, a);
                yyerror(errmsg);
                strcpy(c, a);
            }
            else{
                int it = r->range1;
                char* i = c;
                while(it <= r->range2){
                    *i = a[it];
                    it++;
                    i++;
                }
                *i = '\0';
            }
            break;
        case RSUF:
            if(!(length-1 >= r->range1 && r->range1 >= 0)){
                sprintf(errmsg, "Invalid range [>%d] for string %s\n", r->range1, a);
                yyerror(errmsg);
                strcpy(c, a);
            }
            else{
                int a_start = r->range1;
                int i = 0;
                while(i < a_start){
                    c[i] = a[length - a_start + i];
                    i++;
                }
                c[i] = '\0';
            }
            break;
        case RPRE:
            if(!(length-1 >= r->range1 && r->range1 >= 0)){
                sprintf(errmsg, "Invalid range [<%d] for string %s\n", r->range1, a);
                yyerror(errmsg);
                strcpy(c, a);
            }
            else{
                int it = r->range1;
                int i = 0;
                while(i < it){
                    c[i] = a[i];
                    i++;
                }
                c[i] = '\0';
            }
            break;
        default:
            break;
    }
    return c;
}

char* strExp(char* a, int exp){
    int length = strlen(a);
    char* ref = strdup(a);
    char* c = (char*)malloc(sizeof(char)*(length*exp + 1));
    while(exp){
        strcat(c, ref);
        exp--;
    }
    return c;
}

int main ( int argc, char *argv[] )
{
    if (argc > 1) yyin = (FILE *)fopen(argv[1],"r");
    yyparse();
    fclose(yyin);
    exit(0);
}