#include "HashTable.h"

void read_intput(char* fname){
    FILE* fptr = fopen(fname, "r");
    if(fptr == NULL){
        fprintf(stderr, "Error, couldn't read input");
        exit(EXIT_SUCCESS);
    }

    fclose(fptr);
}

int main(void){
    printf("Hello world\n");
    return 0;
}