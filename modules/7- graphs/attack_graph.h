#ifndef ATTACK_GRAPH_H
#define ATTACK_GRAPH_H

#include "../1- arrays_linkedlist/storage.h"
#include "../4- searching/blacklist.h"


typedef struct AdjNode {
    int userIndex;              // Index of connected user
    struct AdjNode* next;
} AdjNode;

typedef struct {
    char username[50];
    AdjNode* adjList;           // Linked list of neighbors
} GraphNode;

// Graph
typedef struct {
    GraphNode* nodes;           // Array of users
    int numNodes;
    int capacity;
} AttackGraph;

typedef struct {
    size_t ts;
    int failedCount;
    int isBlacklisted;
} AttackMeta;

// Initialization & cleanup
void initAttackGraph(AttackGraph* graph);
void freeAttackGraph(AttackGraph* graph);

// Node management
int findOrAddUserNode(AttackGraph* graph, const char* username);

// Edge management (undirected)
void addEdge(AttackGraph* graph, int u, int v);

void buildAttackGraphFromStorage(
    AttackGraph* graph,
    LoginStorage* storage,
    Blacklist* blacklist,
    int failedThreshold,
    int timeWindowSeconds
);

void bfsAttackSpread(AttackGraph* graph, Blacklist* blacklist);
void dfsAttackSpread(AttackGraph* graph, Blacklist* blacklist);

// Debug / visualization
void printAttackGraph(AttackGraph* graph);

int findNodeIndex(AttackGraph* graph, const char* username);

int bfsSpreadCount(AttackGraph* graph, int startIdx);

int dfsSpreadCount(AttackGraph* graph, int startIdx);

#endif