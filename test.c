#include "stdio.h"
#include "stdlib.h"
#include <string.h>

char* shit = "FUCKKKKKKKKK";
const int one = 1e4;

typedef struct test{
    char* c;
    int vector[10];
    int size;
} test;

test* init(){
    test* return_val = (test*)malloc(sizeof(test));
    return_val->c = "";
    // return_val->vector[9] = 4;
    // return_val->size = 1;
    return return_val;

}

void testChar(char* char_array){
    char* c = (char*)malloc(sizeof(char)*101);
    c[0] = 's';
    c[1] = 's';
    c[2] = 'h';
    c[3] = 'i';
    c[4] = 't';
    c[5] = '\0';
    strcpy(char_array, c);
    free(c);
}

int main(int argc, char *argv[]){
    char instr[101] = {'a', 'b', 'o'};
    printf("%s\n", instr);
    testChar(instr);
    printf("%s\n", instr);

}
