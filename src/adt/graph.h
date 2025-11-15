// #ifndef GRAPH_H
// #define GRAPH_H

// #include "boolean.h"

// typedef void* NodeType;

// // Edge node (linked list of outgoing edges / adjacency list elements)
// typedef struct EdgeNode {
//     int dest;                  // Index of destination vertex
//     struct EdgeNode* next;     // Next outgoing edge
// } EdgeNode;

// // Graph structure
// typedef struct {
//     int numVertices;           // Number of vertices
//     EdgeNode** adjLists;       // Array of adjacency lists (outgoing edges)
//     NodeType* vertices;        // Optional data for each vertex
// } Graph;

// // Create single adjacency list element
// EdgeNode* CreateEdgeNode(int dest);

// // Create a directed graph with n vertices
// Graph* CreateGraph(int n);

// // Destroy a graph and free all memory
// void DestroyGraph(Graph* g);

// // Add a directed edge v1 → v2
// void AddEdge(Graph* g, int v1, int v2);

// // Remove a directed edge v1 → v2
// void RemoveEdge(Graph* g, int v1, int v2);

// // Check if edge v1 → v2 exists
// boolean HasEdge(Graph* g, int v1, int v2);

// // Print graph adjacency list
// void PrintGraph(Graph* g);

// #endif
