#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../../1- arrays_linkedlist/storage.h"
#include "../../2- stack/suspicious_stack.h"
#include "../../4- searching/blacklist.h"
#include "../attack_graph.h"

/* ANSI Colors */
#define GREEN  "\033[0;32m"
#define CYAN   "\033[0;36m"
#define RESET  "\033[0m"

// ------------------------
// Print connected component sizes using BFS
// ------------------------
void printGraphComponentSummary(AttackGraph* graph) {
    int* visited = calloc(graph->numNodes, sizeof(int));
    int componentCount = 0;

    printf("\n=== CONNECTED COMPONENT SUMMARY ===\n");

    for (int i = 0; i < graph->numNodes; i++) {
        if (!visited[i]) {
            componentCount++;

            int* queue = malloc(graph->numNodes * sizeof(int));
            int front = 0, rear = 0;
            int size = 0;

            visited[i] = 1;
            queue[rear++] = i;

            while (front < rear) {
                int u = queue[front++];
                size++;
                for (AdjNode* n = graph->nodes[u].adjList; n; n = n->next) {
                    if (!visited[n->userIndex]) {
                        visited[n->userIndex] = 1;
                        queue[rear++] = n->userIndex;
                    }
                }
            }

            free(queue);
            printf("Component %d: %d users\n", componentCount, size);
        }
    }

    free(visited);
    printf("Total components: %d\n", componentCount);
}

// ------------------------
// Main test program
// ------------------------
int main(void) {
    const char* dataset = "../../../datasets/realistic_login_dataset.csv";

    printf("%s=== MODULE 7: ATTACK GRAPH TEST ===%s\n", CYAN, RESET);

    // --------------------------
    // Load login dataset
    // --------------------------
    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, dataset);
    printf(GREEN "[OK] Loaded %d login records\n" RESET, storage.arraySize);

    // --------------------------
    // Build suspicious tracker and blacklist
    // --------------------------
    SuspiciousTracker tracker;
    initSuspiciousTracker(&tracker, 5); // threshold 5
    buildUserStacks(&tracker, &storage);

    Blacklist blacklist;
    initBlacklist(&blacklist);
    populateBlacklist(&blacklist, &tracker, 10); // top 10 suspicious
    printf(GREEN "[OK] Blacklist generated (%d users)\n" RESET, blacklist.size);

    // --------------------------
    // Build attack graph with conditions
    // --------------------------
    AttackGraph graph;
    initAttackGraph(&graph);

    int failedThreshold = 3;  // ≥3 failed logins
    int deltaT = 300;         // 5 minutes in seconds

    buildAttackGraphFromStorage(&graph, &storage, &blacklist, failedThreshold, deltaT);
    printf(GREEN "[OK] Attack graph built (%d nodes)\n" RESET, graph.numNodes);

    // --------------------------
    // Print first 5 blacklisted users spread
    // --------------------------
    printf("\n%s[BLACKLIST SPREAD SUMMARY - FIRST 5 USERS]%s\n", CYAN, RESET);
    BlacklistNode* node = blacklist.head;
    for (int i = 0; i < 5 && node != NULL; i++, node = node->next) {
        int idx = findNodeIndex(&graph, node->username);
        if (idx == -1) continue;

        int bfsCount = bfsSpreadCount(&graph, idx);
        int dfsCount = dfsSpreadCount(&graph, idx);

        printf("%d) User: %-12s | BFS Spread: %3d | DFS Spread: %3d\n",
               i+1, node->username, bfsCount, dfsCount);
    }

    // --------------------------
    // Print connected component summary
    // --------------------------
    printGraphComponentSummary(&graph);

    // --------------------------
    // Cleanup
    // --------------------------
    freeAttackGraph(&graph);
    freeBlacklist(&blacklist);
    freeStorage(&storage);

    printf("\n%s=== MODULE 7 TEST COMPLETE ===%s\n", CYAN, RESET);
    return 0;
}