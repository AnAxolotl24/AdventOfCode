#include <stdio.h>
#include <stdlib.h>

#define MAX_NEIGHBOR 4
#define MAX_GRAPH_SIZE 2027
#define SIDE_LENGTH 41

typedef struct GraphNode{
    int id;
    int n_num;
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
    res->n_num = 0;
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
        res->NodeList[i] = GraphNode_pointer_initialization(i);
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

Graph* make_graph(char* filename){
    FILE* fptr = fopen(filename, "r");
    if(fptr == NULL){
        fprintf(stderr, "Error : couldn't make graph, file not found\n");
        exit(EXIT_FAILURE);
    }
    Graph* res = Graph_pointer_initialization(MAX_GRAPH_SIZE);
    char c = 0;
    char str[10] = "";
    int str_ind = 0;
    int current = 0;
    int num = 0;
    while(fscanf(fptr, "%c", &c) == 1){
        if(c == '-'){
            current = str_to_int(str);
            str_clear(str);
            str_ind = 0;
        }else if(c == ','){
            num = str_to_int(str);
            if(res->NodeList[current]->n_num == 4 || res->NodeList[num]->n_num == 4){
                printf("Too many neighbors\n");
                exit(EXIT_SUCCESS);
            }
            res->NodeList[current]->neighbors[res->NodeList[current]->n_num++] = num;
            res->NodeList[num]->neighbors[res->NodeList[num]->n_num++] = current;
            str_clear(str);
            str_ind = 0;
        }else if(c == '\n'){
            num = str_to_int(str);
            if(res->NodeList[current]->n_num == 4 || res->NodeList[num]->n_num == 4){
                printf("Too many neighbors\n");
                exit(EXIT_SUCCESS);
            }
            res->NodeList[current]->neighbors[res->NodeList[current]->n_num++] = num;
            res->NodeList[num]->neighbors[res->NodeList[num]->n_num++] = current;
            str_clear(str);
            str_ind = 0;
        }else{
            str[str_ind++] = c;
        }
    }
    fclose(fptr);
    return res;
}

int find_corner(Graph* graph){
    for(size_t i = 0; i < graph->size; ++i){
        if(graph->NodeList[i]->n_num == 2){
            return i;
        }
    }
    return 0;
}

size_t count_nodes(Graph* graph){
    size_t acc = 0;
    for(size_t i = 0; i < graph->size; ++i){
        if(graph->NodeList[i]->n_num != 0){
            ++acc;
        }
    }
    return acc;
}

void graph_array_display(int* arr, int size){
    if(size == 0){
        printf("[]\n");
        return;
    }
    printf("[");
    for(int i = 0; i < size - 1; ++i){
        printf("%d, ", arr[i]);
    }
    printf("%d]\n", arr[size-1]);
}

int graph_next_node(Graph* graph, int curr, int prev){
    for(int i = 0; i < graph->NodeList[curr]->n_num; ++i){
        int considered = graph->NodeList[curr]->neighbors[i];
        if(considered != prev){
            if(graph->NodeList[considered]->n_num < 4){
                return considered;
            }
        }
    }
    fprintf(stderr, "Error : No node found\n");
    printf("For curr = %d && prev = %d\n", curr, prev);
    printf("Number of neighbors : %d\n", graph->NodeList[1207]->n_num);
    graph_array_display(graph->NodeList[curr]->neighbors, 4);
    exit(EXIT_SUCCESS);
    return 0;
}

void graph_remove_neighbor(Graph* graph, int target, int removed){
    int done = 0;
    for(int i = 0; i < graph->NodeList[target]->n_num; ++i){
        if(!done){
            if(graph->NodeList[target]->neighbors[i] == removed){
                graph->NodeList[target]->neighbors[i] = 0;
                done = 1;
            }
        }else{
            graph->NodeList[target]->neighbors[i-1] = graph->NodeList[target]->neighbors[i];
        }
    }
    graph->NodeList[target]->neighbors[3] = 0;
    --graph->NodeList[target]->n_num;
}

void problem1(char* filename){
    Graph* graph = make_graph(filename);
    int currentNode = find_corner(graph);
    int previousNode = 0;
    int nextNode = 0;
    int Line = 0;
    //int debug = 0;
    while(Line != ((SIDE_LENGTH/2))){
        nextNode = graph_next_node(graph, currentNode, previousNode);
        /*
        if(debug > 50){
            printf("Done\n");
            exit(EXIT_SUCCESS);
        }
        ++debug;
        */
        //printf("Line Node : %d\n", currentNode);
        //printf("Next Node : %d\n", nextNode);
        //printf("Number of neighbors : %d\n", graph->NodeList[currentNode]->n_num);
        for(int i = 0; i < graph->NodeList[currentNode]->n_num; ++i){
            graph_remove_neighbor(graph, graph->NodeList[currentNode]->neighbors[i], currentNode);
        }
        previousNode = currentNode;
        currentNode = nextNode;
        if(graph->NodeList[currentNode]->n_num == 1){
            ++Line;
            printf("Corner Node %d\n", currentNode);
            previousNode = currentNode;
            currentNode = graph->NodeList[previousNode]->neighbors[0];
            graph_remove_neighbor(graph, currentNode, previousNode);
        }
    }
    for(int i = 0; i < (SIDE_LENGTH/2); ++i){
        nextNode = graph_next_node(graph, currentNode, previousNode);
        previousNode = currentNode;
        currentNode = nextNode;
    }
    printf("Solution : %d", currentNode);
}


int main(void){
    //input_preview("input");
    Graph* test = make_graph("input");
    //printf("Number of neighbors : %d\n", test->NodeList[906]->n_num);
    problem1("input");
    Graph_pointer_free(test);
    return 0;
}