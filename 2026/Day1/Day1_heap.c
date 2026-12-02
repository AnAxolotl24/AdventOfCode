#include <stdio.h>
#include <stdlib.h>

typedef enum type {
    MAX,
    MIN
} Type;

typedef struct Node{
    int id;
    int value;
} Node;

typedef struct Heap{
    int* index;
    int last;
    Node* arr;
    Type heap_type;
} Heap;

Heap* heap_initialization(size_t len, Type t){
    Heap* heap = (Heap*)malloc(sizeof(int) * len);
    if(heap == NULL){
        fprintf(stderr, "Error : cannot initialize heap, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    heap->arr = (Node*)calloc(len, sizeof(Node));
    heap->index = (int*)malloc(sizeof(int) * len);
    heap->last = 0;
    for(size_t i = 0; i < len; ++i){
        heap->index[i] = -1;
    }
    if(heap->arr == NULL || heap->index == NULL){
        fprintf(stderr, "Error : cannot initialize heap, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    heap->heap_type = t;
    return heap;
}

void heap_swap(Heap* heap, int i, int j){
    Node tmp = heap->arr[i];
    heap->arr[i] = heap->arr[j];
    heap->arr[j] = tmp;

}

void heap_stabilize(Heap* heap, int id){
    if(heap->heap_type == MAX){
        while(heap->arr[heap->index[id]].value > heap->arr[(heap->index[id] - 1)/2].value){
            heap_swap(heap, heap->index[id], (heap->index[id] - 1)/2);
            heap->index[heap->arr[heap->index[id]].id] = heap->index[id];
            heap->index[id] = (heap->index[id] - 1)/2;
        }
    }else{
        while(heap->arr[heap->index[id]].value < heap->arr[(heap->index[id] - 1)/2].value){
            heap_swap(heap, heap->index[id], (heap->index[id] - 1)/2);
            heap->index[heap->arr[heap->index[id]].id] = heap->index[id];
            heap->index[id] = (heap->index[id] - 1)/2;
        }
        while(heap->arr[heap->index[id]].value > heap->arr[2*heap->index[id]].value && 2*heap->index[id] < heap->last){
            heap_swap(heap, heap->index[id], 2*heap->index[id]);
            heap->index[heap->arr[heap->index[id]].id] = heap->index[id];
            heap->index[id] = 2*heap->index[id];
        }
        while(heap->arr[heap->index[id]].value > heap->arr[2*heap->index[id] + 1].value && (2*heap->index[id] + 1) < heap->last){
            heap_swap(heap, heap->index[id], 2*heap->index[id] + 1);
            heap->index[heap->arr[heap->index[id]].id] = heap->index[id];
            heap->index[id] = 2*heap->index[id] + 1;
        }
    }
}

int node_get_top_id(Node n1, Node n2, Node n3, Type t){
    if(t == MAX){
        if(n1.value > n2.value){
            if(n1.value > n3.value){
                return n1.id;
            }else{
                return n3.id;
            }
        }else if(n2.value > n3.value){
            return n2.id;
        }else{
            return n3.id;
        }
    }else{
        if(n1.value < n2.value){
            if(n1.value < n3.value){
                return n1.id;
            }else{
                return n3.id;
            }
        }else if(n2.value < n3.value){
            return n2.id;
        }else{
            return n3.id;
        }
    }
}

int* heap_top(Heap* heap){
    int* top = (int*)malloc(sizeof(int) * 3);
    if(heap->heap_type == MAX){
        top[0] = heap->arr[0].id;
        if(heap->arr[1].value > heap->arr[2].value){
            top[1] = heap->arr[1].id;
            top[2] = node_get_top_id(heap->arr[2], heap->arr[3], heap->arr[4], MAX);
            return top;
        }else{
            top[1] = heap->arr[2].id;
            top[2] = node_get_top_id(heap->arr[1], heap->arr[5], heap->arr[6], MAX);
            return top;
        }
    }else{
        top[0] = heap->arr[0].id;
        if(heap->arr[1].value < heap->arr[2].value){
            top[1] = heap->arr[1].id;
            top[2] = node_get_top_id(heap->arr[2], heap->arr[3], heap->arr[4], MIN);
            return top;
        }else{
            top[1] = heap->arr[2].id;
            top[2] = node_get_top_id(heap->arr[1], heap->arr[5], heap->arr[6], MIN);
            return top;
        }
    }
}

void heap_add(Heap* heap, int id){
    if(heap->index[id] == -1){
        Node res;
        res.id = id;
        res.value = 1;
        heap->index[id] = heap->last;
        heap->arr[heap->last] = res;
        ++heap->last;
        heap_stabilize(heap, id);
    }else{
        ++heap->arr[heap->index[id]].value;
        heap_stabilize(heap, id);
    }
}

void problem1(){
    FILE* fptr = fopen("input.txt", "r");
    Heap* heap = heap_initialization(1000, MAX);
    int num;
    if(fptr == NULL){
        fprintf(stderr, "Error : Unable to access file\n");
        exit(EXIT_FAILURE);
    }
    while(fscanf(fptr, "%d\n", &num) == 1){
        heap_add(heap, num);
    }
    fclose(fptr);
    int* res = heap_top(heap);
    printf("problem 1 result  : %d %d %d\n", res[0], res[1], res[2]);
    printf("problem 1 answer : %d\n", res[0] * res[1] * res[2]);
}

void problem2(){
    FILE* fptr = fopen("input.txt", "r");
    Heap* heap = heap_initialization(1000, MIN);
    int num;
    if(fptr == NULL){
        fprintf(stderr, "Error : Unable to access file\n");
        exit(EXIT_FAILURE);
    }
    while(fscanf(fptr, "%d\n", &num) == 1){
        heap_add(heap, num);
    }
    fclose(fptr);
    int* res = heap_top(heap);
    printf("problem 2 result : %d %d %d\n", res[0], res[1], res[2]);
    printf("problem 2 answer : %d\n", res[0] * res[1] * res[2]);
}

/*Min/Max heap algorithm : 
n = how many numbers in the input file
*heap_initialization* : 
    suppose malloc / calloc is O(1)
    Complexity of O(n)
    more exactly C(n) ~ n

*heap_swap* :
    Complexity of O(1)
    more exactly C(n) ~ 3

*heap_stabilize*
    Complexity of O(log(k)) with k = number of value entered in heap when function called
        ~ O(log(n))
        C(n) <= 2*log(n) at worst
    
*node_get_top_id* :
    Complexity of O(1)

*heap_add*
    Complexity of O(log(n)) due to heap_stabilize call

Total : 
    heap_add n times (for all elements of the input)
    O(nlog(n))
    C(n) ~ 2*nlog(n)
    better than worst case of brute force for n < 16
    better than best case of brute force for n < 2
    (Rough calculation didn't compute average case for both algorithm)
*/

int main(void){
    problem1();
    problem2();
    return 0;
}

