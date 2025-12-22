#include "../../1- arrays_linkedlist/storage.h"
#include "../attack_graph.h"
#include <stdio.h>
#include <stdlib.h>

// ANSI color codes
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define RESET   "\x1b[0m"

// Check if file exists
int fileExists(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) return 0;
    fclose(f);
    return 1;
}

// Export graph to DOT for visualization
void exportDOT(AttackGraph* graph, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) return;
    fprintf(f, "graph G {\n");
    for (int i = 0; i < graph->numNodes; i++) {
        AdjNode* cur = graph->nodes[i].adjList;
        while (cur) {
            if (i < cur->userIndex) // avoid duplicate edges
                fprintf(f, "  \"%s\" -- \"%s\";\n",
                        graph->nodes[i].username,
                        graph->nodes[cur->userIndex].username);
            cur = cur->next;
        }
    }
    fprintf(f, "}\n");
    fclose(f);
    printf(GREEN "DOT file exported to %s\n" RESET, filename);
}

void analyzeDataset(const char* filename) {
    printf(BLUE "\n=== Analyzing dataset: %s ===\n" RESET, filename);

    if (!fileExists(filename)) {
        printf(RED "Error: Dataset '%s' does not exist or cannot be opened.\n" RESET, filename);
        return;
    }

    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, filename);
    if (storage.arraySize == 0) {
        printf(RED "Error: Dataset '%s' could not be loaded or is empty.\n" RESET, filename);
        freeStorage(&storage);
        return;
    }

    AttackGraph graph;
    initAttackGraph(&graph);

    Blacklist blacklist = {0}; // empty blacklist

    int failedThreshold = 3;
    int deltaT = 60; // seconds
    buildAttackGraphFromStorage(&graph, &storage, &blacklist, failedThreshold, deltaT);

    printAttackGraph(&graph);

    // Density
    int edgeCount = 0;
    for (int i = 0; i < graph.numNodes; i++) {
        AdjNode* cur = graph.nodes[i].adjList;
        while (cur) { edgeCount++; cur = cur->next; }
    }
    edgeCount /= 2; // undirected edges counted twice
    double density = (graph.numNodes > 1) ? (2.0 * edgeCount) / (graph.numNodes * (graph.numNodes - 1)) : 0;
    printf(YELLOW "Graph Density: %.3f\n" RESET, density);

    // Spread per user
    int minSpread = graph.numNodes, maxSpread = 0, totalSpread = 0;
    printf(YELLOW "\nSpread per user:\n" RESET);
    for (int i = 0; i < graph.numNodes; i++) {
        int bfsCount = bfsSpreadCount(&graph, i);
        int dfsCount = dfsSpreadCount(&graph, i);
        if (bfsCount < minSpread) minSpread = bfsCount;
        if (bfsCount > maxSpread) maxSpread = bfsCount;
        totalSpread += bfsCount;
        printf("%-15s | BFS: %3d | DFS: %3d\n", graph.nodes[i].username, bfsCount, dfsCount);
    }
    double avgSpread = (graph.numNodes > 0) ? ((double)totalSpread / graph.numNodes) : 0;
    printf(YELLOW "\nSpread Summary: min=%d, max=%d, avg=%.2f\n" RESET, minSpread, maxSpread, avgSpread);

    // Export DOT file for visualization
    char dotFile[128];
    snprintf(dotFile, sizeof(dotFile), "%s.dot", filename);
    exportDOT(&graph, dotFile);

    freeAttackGraph(&graph);
    freeStorage(&storage);
}

int main() {
    const char* datasets[] = {
        "datasets/fully_connected.csv",
        "datasets/random_network.csv",
        "datasets/small_network.csv",
        "datasets/sparse_network.csv",
    };
    int numDatasets = sizeof(datasets) / sizeof(datasets[0]);

    for (int i = 0; i < numDatasets; i++) {
        analyzeDataset(datasets[i]);
    }

    printf(GREEN "\nAll datasets analyzed successfully.\n" RESET);
    return 0;
}