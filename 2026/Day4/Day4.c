#include "HashTable.h"

void clear_occ(HashTable* hash){
    hashtable_insert(hash, "r", 0);
    hashtable_insert(hash, "o", 0);
    hashtable_insert(hash, "y", 0);
    hashtable_insert(hash, "g", 0);
    hashtable_insert(hash, "b", 0);
    hashtable_insert(hash, "v", 0);
}

char* string_initialize(unsigned int size){
    char* res = (char*)malloc(sizeof(char) * (size+1));
    for(unsigned int i = 0; i < size; ++i){
        res[i] = 'X';
    }
    res[size] = '\0';
    return res;
}

unsigned int count_letters(HashTable* occ){
    int acc = (hashtable_get(occ, "r") != 0);
    acc += (hashtable_get(occ, "o") != 0);
    acc += (hashtable_get(occ, "y") != 0);
    acc += (hashtable_get(occ, "g") != 0);
    acc += (hashtable_get(occ, "b") != 0);
    acc += (hashtable_get(occ, "v") != 0);
    return acc;
}

unsigned int solve(char* line, char* window, HashTable* occ){
    unsigned int size = count_letters(occ);
    int index = 0;
    unsigned int i = 0;
    if(size < 2){
        return 1;
    }
    window[size] = '\0';
    while(true){
        for(i = 0; i < size; ++i){
            if(line[index + i] == '\0'){
                display_string(window);
                return size;
            }
            if(window[i] == 'X' || index == 0){
                window[i] = line[index + i];
            }else{
                if(line[index + i] == 'X'){
                    continue;
                }
                if(window[i] != line[index + i]){
                    ++size;
                    index = -size;
                    break;
                }
            }
        }
        index += size;
    }
}

void problem1(char* fname){
    HashTable* occ = initialize_hashtable(103);
    clear_occ(occ);
    FILE* fptr = fopen(fname, "r");
    if(fptr == NULL){
        fprintf(stderr, "Error : couldn't open file\n");
        exit(EXIT_SUCCESS);
    }
    char* c = string_initialize(1);
    char* line = string_initialize(10);
    char* window = string_initialize(10);
    int index = 0;
    int acc = 0;
    count_letters(occ);
    while(fscanf(fptr, "%c", c) == 1){
        printf("%c", c[0]);
        if(c[0] == '\n'){
            line[index] = '\0';
            index = -1;
            acc += solve(line, window, occ);
            clear_occ(occ);
        }else if(c[0] == '?'){
            line[index] = 'X';
        }else{
            line[index] = c[0];
            hashtable_incr(occ, c);
        }
        ++index;
    }
    printf("Answer : %d\n", acc);



    free(line);
    free(window);
    hashtable_free(occ);
}

void problem2(char* fname){
    HashTable* occ = initialize_hashtable(103);
    clear_occ(occ);
    FILE* fptr = fopen(fname, "r");
    if(fptr == NULL){
        fprintf(stderr, "Error : couldn't open file\n");
        exit(EXIT_SUCCESS);
    }
    char* c = string_initialize(1);
    char* line = string_initialize(10);
    char* window = string_initialize(10);
    int index = 0;
    int acc = 0;
    count_letters(occ);
    while(fscanf(fptr, "%c", c) == 1){
        printf("%c", c[0]);
        if(c[0] == '\n'){
            line[index] = '\0';
            index = -1;
            acc += solve(line, window, occ);
            clear_occ(occ);
        }else if(c[0] == '?'){
            line[index] = 'X';
        }else{
            line[index] = c[0];
            hashtable_incr(occ, c);
        }
        ++index;
    }
    printf("Answer : %d\n", acc);



    free(line);
    free(window);
    hashtable_free(occ);
}

int main(void){
    problem1("input.txt");
    return 0;
}