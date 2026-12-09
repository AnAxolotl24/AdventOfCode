#include "Stack.h"

typedef enum Operation{
    Append,
    Mult,
    Div,
    Replace,
    Oct,
    Bksp,
    Empty,
} Operation;

typedef struct Command{
    Operation op;
    int a;
    int b;
} Command;

const size_t LEN = 10;

Command* initialize_command_array(size_t len){
    Command* arr = (Command*)malloc(sizeof(*arr) * len);
    if(arr == NULL){
        fprintf(stderr, "Error : couldn't initialize command array, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    for(size_t i = 0; i < len; ++i){
        Command tmp = {Empty, -1, -1};
        arr[i] = tmp;
    }
    return arr;
}

void free_command_arr(Command* arr){
    free(arr);
}

void display_command(Command com){
    printf("(");
    switch(com.op){
        case Append:
            printf("Append,");
            break;
        case Mult:
            printf("Mult, ");
            break;
        case Div:
            printf("Div, ");
            break;
        case Replace:
            printf("Replace, ");
            break;
        case Oct:
            printf("Octal, ");
            break;
        case Bksp:
            printf("Backspace, ");
            break;
        default:
            printf("Empty, ");
            break;
    }
    printf("%d, %d)", com.a, com.b);
}

void display_command_array(Command* arr, size_t len){
    printf("[");
    for(size_t i = 0; i < len - 1; ++i){
        display_command(arr[i]);
        printf(", ");
    }
    display_command(arr[len-1]);
    printf("]\n");
}

Command* read_input(char* fname){
    FILE* fptr = fopen(fname, "r");
    if(fptr == NULL){
        fprintf(stderr, "Error, couldn't read input");
        exit(EXIT_SUCCESS);
    }
    Command* commands = initialize_command_array(LEN);
    char c = 0;
    int a = -1;
    int b = -1;
    int index = 0;
    Operation op = Empty;
    while(fscanf(fptr, "%c", &c) == 1){
        if(c != '\n'){
            if(c == '['){
                op = Empty;
                a = -1;
                b = -1;
            }else if(c== ']'){
                if(op == Empty){
                    Command tmp = {Append, a, b};
                    commands[index] = tmp;;
                    ++index;
                }else{
                    Command tmp = {op, a, b};
                    commands[index] = tmp;
                    ++index;
                }
            }else if(c == '*'){
                op = Mult;
            }else if(c == '/'){
                op = Div;
            }else if(c == '>'){
                op = Replace;
            }else if(c == 't'){
                op = Oct;
            }else if(c == 'p'){
                op = Bksp;
            }else if(c >= '0' && c <= '9'){
                if(a == -1){
                    a = c - '0';
                }else{
                    b = c - '0';
                }
            }
        }
    }
    fclose(fptr);
    return commands;
}

int addend(int x, int n){
    return x*10 + n;
}

int multiply(int x, int a){
    return x*a;
}

int divide(int x, int a){
    return (x/a);
}

int replace(int x, int a, int b){
    if(x == a){
        return b;
    }
    int digits[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int index = 0;
    int factor = 10;
    while(x != 0){
        digits[index] = x - ((int)(x/factor))*factor;
        x /= 10;
        ++index;
    }
    int res = 0;
    factor = 1;
    for(int i = 0; i < index; ++i){
        if(digits[i] == a){
            digits[i] = b;
        }
        res += digits[i] * factor;
        factor *= 10;
    }
    return res;
}

int octal(int x){
    int res = 0;
    int factor = 1;
    while(x > 0){
        res += (x%8 * factor);
        x /= 8;
        factor *= 10;
    }
    return res;
}

int backspace(int x){
    return x/10;
}

int pattern_matching(Command com, int x){
    switch(com.op){
        case Append:
            return addend(x, com.a);
        case Mult:
            return multiply(x, com.a);
        case Div:
            return divide(x, com.a);
        case Replace:
            return replace(x, com.a, com.b);
        case Oct:
            return octal(x);
        case Bksp:
            return backspace(x);
        default:
            return x;
    }
}

void problem1(Command* commands){
    int occ[10000];
    for(int i = 0; i < 10000; ++i){
        occ[i] = 0;
    }
    int x = 0, x_i = 0, x_j = 0;
    for(int i = 0; i < 9; ++i){
        x_i = pattern_matching(commands[i], 0);
        occ[x_i] = 1;
        for(int j = 0; j < 9; ++j){
            x_j = pattern_matching(commands[j], x_i);
            occ[x_j] = 1;
            for(int k = 0; k < 9; ++k){
                x = pattern_matching(commands[k], x_j);
                occ[x] = 1;
            }
        }
    }
    int res = 0;
    for(int n = 0; n < 1000; ++n){
        if(occ[n]){
            res += n;
        }
    }
    printf("Problem 1 answer : %d\n", res);
}

void problem2(Command* commands){
    int* done = (int*)calloc(10000, sizeof(int));
    unsigned int res = 0;
    Stack* stack = stack_initialize();
    stack_push(stack, 0);
    while(!stack_is_empty(stack)){
        int tmp = stack_head(stack);
        stack_pop(stack);
        if(!done[tmp]){
            done[tmp] = 1;
            res += tmp;
            for(int i = 0; i < 9; ++i){
                int add = pattern_matching(commands[i], tmp);
                if(add < 10000){
                    stack_push(stack, add);
                }
            }
        }
    }
    printf("Problem 2 answer : %u\n", res);
    free(done);
    stack_free(stack);
}

int main(void){
    Command* test = read_input("input.txt");
    display_command_array(test, LEN);
    problem1(test);
    problem2(test);
    /*
    printf("Test append : %d\n",pattern_matching(test[0], 0));
    printf("Test multiply : %d\n", pattern_matching(test[1], 3));
    printf("Test divide : %d\n", pattern_matching(test[3], 8));
    printf("Test replace : %d\n", pattern_matching(test[2], 6141));
    printf("Test octal : %d\n", pattern_matching(test[4], 421));
    printf("Test backspace : %d\n", pattern_matching(test[8], 635));
    printf("Test empty : %d\n", pattern_matching(test[9], 32));
    */
    free_command_arr(test);
    return 0;
}