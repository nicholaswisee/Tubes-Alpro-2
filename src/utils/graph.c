// #include "../adt/graph.h"
// #include <stdlib.h>

// EdgeNode* CreateEdgeNode(int dest) {
//     EdgeNode* newNode = (EdgeNode*) malloc(sizeof(EdgeNode));
//     if (!newNode) return NULL;
//     newNode->dest = dest;
//     newNode->next = NULL;
//     return newNode;
// }

// Graph* CreateGraph(int n) {
//     Graph* g = (Graph*) malloc(sizeof(Graph));
//     if (!g) return NULL;

//     g->numVertices = n;
//     g->adjLists = (EdgeNode**) malloc(n * sizeof(EdgeNode*));
//     g->vertices = (NodeType*) malloc(n * sizeof(NodeType));

//     if (!g->adjLists || !g->vertices) {
//         free(g->adjLists);
//         free(g->vertices);
//         free(g);
//         return NULL;
//     }

//     for (int i = 0; i < n; i++) {
//         g->adjLists[i] = NULL;
//         g->vertices[i] = NULL;
//     }

//     return g;
// }

// void DestroyGraph(Graph* g) {
//     if (!g) return;

//     for (int i = 0; i < g->numVertices; i++) {
//         EdgeNode* curr = g->adjLists[i];
//         while (curr) {
//             EdgeNode* temp = curr;
//             curr = curr->next;
//             free(temp);
//         }
//     }

//     free(g->adjLists);
//     free(g->vertices);
//     free(g);
// }

// void AddEdge(Graph* g, int v1, int v2) {
//     if (!g || v1 >= g->numVertices || v2 >= g->numVertices) return;

//     // Avoid duplicate edges
//     if (hasEdge(g, v1, v2)) return;

//     EdgeNode* newNode = createEdgeNode(v2);
//     newNode->next = g->adjLists[v1];
//     g->adjLists[v1] = newNode;	
// }

// void RemoveEdge(Graph* g, int v1, int v2) {
//     if (!g || v1 >= g->numVertices || v2 >= g->numVertices) return;

//     EdgeNode** curr = &g->adjLists[v1];
//     while (*curr) {
//         if ((*curr)->dest == v2) {
//             EdgeNode* temp = *curr;
//             *curr = (*curr)->next;
//             free(temp);
//             break;
//         }
//         curr = &((*curr)->next);
//     }
// }

// boolean HasEdge(Graph* g, int v1, int v2) {
//     if (!g || v1 >= g->numVertices || v2 >= g->numVertices) return false;

//     EdgeNode* curr = g->adjLists[v1];
//     while (curr) {
//         if (curr->dest == v2)
//             return true;
//         curr = curr->next;
//     }
//     return false;
// }

// void PrintGraph(Graph* g) {
//     if (!g) return;
//     for (int i = 0; i < g->numVertices; i++) {
//         printf("Vertex %d ->", i);
//         EdgeNode* curr = g->adjLists[i];
//         while (curr) {
//             printf(" %d", curr->dest);
//             curr = curr->next;
//         }
//         printf("\n");
//     }
// }