#include <stdio.h>
#include <stdlib.h>

#define MAX_NEIGHBOR 4
#define MAX_GRAPH_SIZE 2027


typedef struct GraphNode{
    int id;
    int* neighbors;
} GraphNode;

typedef struct Graph{
    size_t size;
    GraphNode** NodeList;
} Graph;

GraphNode* GraphNode_pointer_initialization(int id){
    GraphNode* res = malloc(sizeof(GraphNode));
    if(res == NULL){
        fprintf(stderr, "Error, couldn't initialize GraphNode pointer, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->neighbors = calloc(MAX_NEIGHBOR, sizeof(int));
    if(res->neighbors == NULL){
        fprintf(stderr, "Error, couldn't initialize GraphNode pointer, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->id = id;
    return res;
}

Graph* Graph_pointer_initialization(size_t size){
    Graph* res = malloc(sizeof(Graph));
    if(res == NULL){
        fprintf(stderr, "Error, couldn't initialize Graph pointer, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->NodeList = malloc(sizeof(GraphNode*) * size);
    if(res->NodeList == NULL){
        fprintf(stderr, "Error, couldn't initialize Graph pointer, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    for(size_t i = 0; i < size; ++i){
        res->NodeList[i] = NULL;
    }
    res->size = size;
    return res;
}

void GraphNode_pointer_free(GraphNode* node){
    free(node->neighbors);
    free(node);
}

void Graph_pointer_free(Graph* graph){
    for(size_t i = 0; i < graph->size; ++i){
        if(graph->NodeList[i] != NULL){
            GraphNode_pointer_free(graph->NodeList[i]);
        }
    }
    free(graph->NodeList);
    free(graph);
}

void Graph_display(Graph* graph){
    if(graph == NULL){
        fprintf(stderr, "Error, couldn't display graph, graph pointer is NULL\n");
        return;
    }
    for(size_t i = 0; i < graph->size; ++i){
        if(graph->NodeList[i] != NULL){
            printf("%d-", graph->NodeList[i]->id);
            printf("%d", graph->NodeList[i]->neighbors[0]);
            for(int j = 1; j < 4; ++j){
                if(graph->NodeList[i]->neighbors[j] != 0){
                    printf(",");
                    printf("%d", graph->NodeList[i]->neighbors[j]);
                }
            }
            printf("\n");
        }
    }
}

int str_to_int(char* str){
    if(str == NULL){
        fprintf(stderr, "Error : couldn't convert str to int, char pointer is NULL\n");
        return 0;
    }
    int sign = 1;
    if(str[0] == '-'){
        sign = -1;
    }
    int res = 0;
    int i = 0;
    while(str[i] != '\0'){
        res = 10*res + str[i] - '0';
        ++i;
    }
    return sign*res;
}

void str_clear(char* str){
    int i = 0;
    while(str[i] != '\0'){
        str[i] = '\0';
        ++i;
    }
}

void input_preview(char* filename){
    FILE* fptr = fopen(filename, "r");
    if(fptr == NULL){
        fprintf(stderr, "Error : couldn't make graph, file not found\n");
        exit(EXIT_FAILURE);
    }
    char c = 0;
    char str[10] = "";
    int ind_str = 0;
    int min = 1600;
    int max = 0;
    int acc = 0;
    while(fscanf(fptr, "%c", &c) == 1){
        if(c == ',' || c == '-'){
            int num = str_to_int(str);
            if(num < min){
                min = num;
            }
            if(num > max){
                max = num;
            }
            str_clear(str);
            ind_str = 0;
        }else if(c == '\n'){
            int num = str_to_int(str);
            if(num < min){
                min = num;
            }
            if(num > max){
                max = num;
            }
            str_clear(str);
            ind_str = 0;
            ++acc;
        }else{
            str[ind_str++] = c; 
        }
    }
    printf("Number of lines : %d\n", acc);
    printf("Max node id : %d\n", max);
    printf("Min number id : %d\n", min);
    fclose(fptr);
}

Graph* make_graph(char* filename, int* start){
    FILE* fptr = fopen(filename, "r");
    if(fptr == NULL){
        fprintf(stderr, "Error : couldn't make graph, file not found\n");
        exit(EXIT_FAILURE);
    }
    Graph* res = Graph_pointer_initialization(MAX_GRAPH_SIZE);
    char c = 0;
    int neighbor = 0;
    char str[10] = "";
    int str_ind = 0;
    int current = 0;
    int num = 0;
    while(fscanf(fptr, "%c", &c) == 1){
        if(c == '-'){
            current = str_to_int(str);
            res->NodeList[current] = GraphNode_pointer_initialization(current);
            str_clear(str);
            str_ind = 0;
        }else if(c == ','){
            num = str_to_int(str);
            res->NodeList[current]->neighbors[neighbor] = num;
            str_clear(str);
            str_ind = 0;
            ++neighbor;
            neighbor %= 4;
        }else if(c == '\n'){
            if(neighbor == 2){
                *start = current;
            }
            num = str_to_int(str);
            res->NodeList[current]->neighbors[neighbor] = num;
            str_clear(str);
            str_ind = 0;
            neighbor = 0;
        }else{
            str[str_ind++] = c;
        }
    }
    printf("Test");
    fclose(fptr);
    return res;
}
/*
void problem1(char* filename){
    Graph* test = 
}
*/
int main(void){
    int StartNode = 0;
    input_preview("input");
    Graph* test = make_graph("input", &StartNode);
    //Graph_display(test);
    printf("Start Node : %d\n", StartNode);
    Graph_pointer_free(test);
    return 0;
}