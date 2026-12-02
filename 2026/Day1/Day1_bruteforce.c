#include <stdio.h>
#include <stdlib.h>

void product_of_3_max(int* arr, size_t len){
    int* top = (int*)malloc(sizeof(int) * 3);
    top[0] = 0;
    top[1] = 0;
    top[2] = 0;
    for(size_t i = 0; i < len; ++i){
        if(arr[i] > arr[top[0]]){
            if(arr[i] > arr[top[1]]){
                if(arr[i] > arr[top[2]]){
                    top[0] = top[1];
                    top[1] = top[2];
                    top[2] = i;
                }else{
                    top[0] = top[1];
                    top[1] = i;
                }
            }else{
                top[0] = i;
            }
        }
    }
    printf("Problem 1 result : %d %d %d\n", top[0], top[1], top[2]);
    printf("Problem 1 answer : %d\n", top[0] * top[1] * top[2]);
    free(top);
}

void product_of_3_min(int* arr, size_t len){
    int* top = (int*)malloc(sizeof(int) * 3);
    if(arr[0] == 0){
        arr[0] = 1000;
    }
    top[0] = 0;
    top[1] = 0;
    top[2] = 0;
    for(size_t i = 0; i < len; ++i){
        if(arr[i] == 0){
            continue;
        }
        if(arr[i] < arr[top[0]]){
            if(arr[i] < arr[top[1]]){
                if(arr[i] < arr[top[2]]){
                    top[0] = top[1];
                    top[1] = top[2];
                    top[2] = i;
                }else{
                    top[0] = top[1];
                    top[1] = i;
                }
            }else{
                top[0] = i;
            }
        }
    }
    printf("Problem 2 result : %d %d %d\n", top[0], top[1], top[2]);
    printf("Problem 2 answer : %d\n", top[0] * top[1] * top[2]);
    free(top);
}

void problem1(){
    FILE* fptr = fopen("input.txt", "r");
    int c;
    if(fptr == NULL){
        fprintf(stderr, "Error : Unable to access file\n");
        exit(EXIT_FAILURE);
    }
    int* res = (int*)calloc(1000, sizeof(int));
    while(fscanf(fptr, "%d\n", &c) == 1){
        ++res[c];
    }
    fclose(fptr);
    product_of_3_max(res, 1000);
    free(res);
}

void problem2(){
    FILE* fptr = fopen("input.txt", "r");
    int c;
    if(fptr == NULL){
        fprintf(stderr, "Error : Unable to access file\n");
        exit(EXIT_FAILURE);
    }
    int* res = (int*)calloc(1000, sizeof(int));
    while(fscanf(fptr, "%d\n", &c) == 1){
        ++res[c];
    }
    fclose(fptr);
    product_of_3_min(res, 1000);
    free(res);
}

/*Brute force algorithm : 
n = how many numbers in the input file
*read_input* : 
    Complexity of O(n)
    more exactly C(n) ~ n

*product_of_3_max* :
    Complexity of O(n)
    more exactly C(n) ~ 7n in worst case (numbers in input in strictly increasing order)
    or C(n) ~ 2n in best case (numbers in input in strictly decreasing order)

*product_of_3_min* :
    Same as product of 3 max
    Complexity of O(n)
    more exactly C(n) ~ 7n in worst case (numbers in input in strictly decreasing order)
    or C(n) ~ 2n in best case (numbers in input in strictly increasing order)

Total : 
    algorithm for 3 max or 3 min in O(n) time
    more precisely, 3n <= C(n) <= 8n
*/

int main(void){
    problem1();
    problem2();
    return 0;
}