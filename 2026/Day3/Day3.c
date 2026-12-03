#include <stdio.h>
#include <stdlib.h>

typedef struct Matrix{
    int* arr;
    int lines;
    int columns;
} Matrix;

Matrix* matrix_initialization(int l, int c){
    Matrix* res = (Matrix*)malloc(sizeof(Matrix));
    if(res == NULL){
        fprintf(stderr, "Error : couldn't initialize matrix, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->arr = (int*)calloc(l*c, sizeof(int));
    if(res->arr == NULL){
        fprintf(stderr, "Error : couldn't initialize matrix, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->lines = l;
    res->columns = c;
    return res;
}

void matrix_free(Matrix* mat){
    free(mat->arr);
    free(mat);
}

int matrix_get(Matrix* mat, int i, int j){
    if(i >= mat->columns || j >= mat->lines || i < 0 || j < 0){
        return 0;
    }else{
        return mat->arr[j * mat->columns + i];
    }
}

void matrix_display(Matrix* mat){
    for(int i = 0; i < mat->lines*mat->columns; ++i){
        printf("%d ", mat->arr[i]);
    }
}

Matrix* read_input(char* fname){
    FILE* fptr = fopen(fname, "r");
    if(fptr == NULL){
        fprintf(stderr, "Error : couldn't open file\n");
        exit(EXIT_FAILURE);
    }
    Matrix* mat = matrix_initialization(141, 141);
    char c = 0;
    unsigned int count = 0;
    while(fscanf(fptr, "%c", &c) == 1){
        if(c == '.'){
            mat->arr[count] = 0;
            ++count;
        }else if(c == '#'){
            mat->arr[count] = 1;
            ++count;
        }
    }
    fclose(fptr);
    return mat;
}

void problem1(Matrix* mat){
    int acc = 0;
    unsigned int res = 0;
    for(int p = 0; p < mat->lines - 1; ++p){
        for(int i = 0; i < mat->columns - 1; ++i){
            for(int j = 1; j < mat->columns - 1; ++j){
                acc = matrix_get(mat, (i+j), (p+j))*matrix_get(mat, (i+j), p)*matrix_get(mat, i, (p+j))*matrix_get(mat, i, p);
                res += acc;
            }
        }
    }
    printf("Answer : %u\n", res);
}

void problem2(Matrix* mat){
    int acc = 0;
    unsigned int res = 0;
    for(int i = 0; i < mat->lines - 1; ++i){
        for(int j = 0; j < mat->columns - 1; ++j){
            for(int k = 1; k < mat->columns; ++k){
                for(int l = 0; l < k; ++l){
                    acc = matrix_get(mat, j, i)*matrix_get(mat, (j+k - 2*l), (i+k))*matrix_get(mat, (j+k - l), (i + l))*matrix_get(mat, (j - l), (i+k - l));
                    res += acc;
                }
            }
        }
    }
    printf("Answer : %u\n", res);
}

int main(void){
    Matrix* forest = read_input("input.txt");
    problem2(forest);
    matrix_free(forest);
    return 0;
}

