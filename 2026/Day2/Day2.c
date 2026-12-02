#include <stdio.h>
#include <stdlib.h>

typedef struct Hashtable{
    int* arr;
    size_t length;
} Hashtable;

Hashtable* hashtable_initialization(size_t length){
    Hashtable* hash = (Hashtable*)malloc(sizeof(Hashtable));
    if(hash == NULL){
        fprintf(stderr, "Error : couldn't initialize hash table, memory allocation faile\n");
        exit(EXIT_FAILURE);
    }
    hash->arr = (int*)calloc(length, sizeof(int));
    if(hash->arr == NULL){
        fprintf(stderr, "Error : couldn't initialize hash table, memory allocation faile\n");
        exit(EXIT_FAILURE);
    }
    hash->length = length;
    return hash;
}

void hashtable_free(Hashtable* hash){
    free(hash->arr);
    free(hash);
}

size_t hash_division(Hashtable* hash, char c){
    size_t key = c << 8;
    return (key % hash->length);
}

void hashtable_add(Hashtable* hash, char key, int value){
    hash->arr[hash_division(hash, key)] = value;
}

void hashtable_incr(Hashtable* hash, char key){
    ++hash->arr[hash_division(hash, key)];
}

void hashtable_decr(Hashtable* hash, char key){
   --hash->arr[hash_division(hash, key)];
}

int hashtable_get(Hashtable* hash, char key){
    return hash->arr[hash_division(hash, key)];
}

void problem1(){
    Hashtable* hash = hashtable_initialization(701);
    hashtable_add(hash, 'r', 0);
    hashtable_add(hash, 'o', 1);
    hashtable_add(hash, 'y', 2);
    hashtable_add(hash, 'g', 3);
    hashtable_add(hash, 'b', 4);
    hashtable_add(hash, 'v', 5);
    FILE* fptr;
    fptr = fopen("input.txt", "r");
    if(fptr == NULL){
        fprintf(stderr, "Error : Unable to access file\n");
        exit(EXIT_FAILURE);
    }
    char c;
    int acc = 0;
    size_t distance = 0;
    while(fscanf(fptr, "%c", &c) == 1){
        acc = hashtable_get(hash, c) - acc;
        if(acc <= 0){
            acc = 6 + acc;
        }
        distance += acc;
        acc = hashtable_get(hash, c);
    }
    fclose(fptr);
    hashtable_free(hash);
    printf("Problem 1 answer : %lld\n", distance);
}

void problem2(){
    Hashtable* dist = hashtable_initialization(701);
    hashtable_add(dist, 'r', 0);
    hashtable_add(dist, 'o', 1);
    hashtable_add(dist, 'y', 2);
    hashtable_add(dist, 'g', 3);
    hashtable_add(dist, 'b', 4);
    hashtable_add(dist, 'v', 5);

    Hashtable* occ = hashtable_initialization(701);
    hashtable_add(occ, 'r', 0);
    hashtable_add(occ, 'o', 0);
    hashtable_add(occ, 'y', 0);
    hashtable_add(occ, 'g', 0);
    hashtable_add(occ, 'b', 0);
    hashtable_add(occ, 'v', 0);
    FILE* fptr;
    fptr = fopen("input.txt", "r");
    if(fptr == NULL){
        fprintf(stderr, "Error : Unable to access file\n");
        exit(EXIT_FAILURE);
    }
    char* order = "rvbgyo";
    char c = 0;
    while(fscanf(fptr, "%c", &c) == 1){
        hashtable_incr(occ, c);
    }
    fclose(fptr);
    hashtable_incr(occ, 'r');
    size_t distance = 0;
    for(int i = 0; i < 6; ++i){
        int add = 6 * (hashtable_get(occ, order[i]) - 1);
        if(add < 0){
            continue;
        }
        distance += add;
        for(int j = i + 1; j < 6; ++j){
            if(hashtable_get(occ, order[j]) != 0){
                int acc = hashtable_get(dist, order[i]) - hashtable_get(dist, order[j]);
                if(acc < 0){
                    acc = -acc;
                }else{
                    acc = 6 - acc;
                }
                distance += acc;
                break;
            }
        }
    }
    hashtable_free(occ);
    hashtable_free(dist);
    printf("Problem 2 Answer : %lld\n", distance);
}


int main(void){
    problem1();
    problem2();
    return 0;
}