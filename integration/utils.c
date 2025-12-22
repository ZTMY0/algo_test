#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "utils.h"

// Including headers based on your provided structure
#include "../modules/1- arrays_linkedlist/storage.h"
#include "../modules/2- stack/suspicious_stack.h"
#include "../modules/3- queue/login_queue.h"
#include "../modules/4- searching/blacklist.h"
#include "../modules/5- sorting/ranking.h"
#include "../modules/6- trees/classification_tree.h"
#include "../modules/7- graphs/attack_graph.h"

void printMenu() {
    printf("\n=== Malicious Login Monitor ===\n");
    printf("1.  Show first 100 records\n");
    printf("2.  Filter by username\n");
    printf("3.  Filter by IP\n");
    printf("4.  Filter by status\n");
    printf("5.  Show suspicious users (Summary)\n");
    printf("6.  Visualize user stacks (Detailed)\n");
    printf("7.  Show High-Risk Login Queue\n");
    printf("8.  Process next high-risk login\n");
    printf("9.  Show Blacklist\n");
    printf("10. Search username/IP in Blacklist\n");
    printf("11. Show Top Failed Logins (Ranking)\n");
    printf("12. Run User Classification (BST)\n");
    printf("13. Run Attack Graph Spread (BFS/DFS)\n");
    printf("14. Benchmarking Suite\n");
    printf("15. Quit\n");
}

void visualizeSuspiciousStacks(SuspiciousTracker* tracker) {
    if (!tracker || tracker->numUsers == 0) {
        printf("No users tracked.\n");
        return;
    }
    printf("\n--- Detailed User Status Stacks ---\n");
    for (int i = 0; i < tracker->numUsers; i++) {
        UserStack* u = &tracker->stacks[i];
        // Header match: checkSuspicious only takes the stack pointer
        if (!checkSuspicious(u)) continue; 

        printf("User: %-15s | Reason: %-15s | Stack: ", u->username, getSuspiciousReason(u));
        StackNode* node = u->top;
        while (node) { 
            printf("[%s] ", node->status); 
            node = node->next; 
        }
        printf("\n");
    }
}

void showFirstRecords(LoginStorage* storage, int limit) {
    if (!storage || storage->arraySize == 0) {
        printf("Storage is empty.\n");
        return;
    }
    int n = (storage->arraySize < limit) ? storage->arraySize : limit;
    printf("\nDisplaying first %d records:\n", n);
    for (int i = 0; i < n; i++) {
        LoginRecord* r = &storage->recordsArray[i];
        printf("%s | %-12s | %-7s | %-15s | %-15s\n",
               r->timestamp, r->username, r->status, r->ip, r->location);
    }
}

void showBlacklist(Blacklist* bl) {
    if (!bl || bl->size == 0) {
        printf("Blacklist is empty.\n");
        return;
    }
    printf("\n--- Current Blacklist ---\n");
    BlacklistNode* node = bl->head;
    while (node) { 
        printf(">> %s\n", node->username); 
        node = node->next; 
    }
}

void searchBlacklist(Blacklist* bl, const char* entry) {
    if (!bl || !entry) return;
    // Using both search methods as defined in your header
    int foundLinear = isBlacklistedLinear(bl, entry);
    int foundBinary = isBlacklistedBinary(bl, entry);
    
    printf("\nSearch Results for '%s':\n", entry);
    printf("  - Linear Search: %s\n", foundLinear ? "FOUND" : "NOT FOUND");
    printf("  - Binary Search: %s\n", foundBinary ? "FOUND" : "NOT FOUND");
}

void runUserClassification(LoginStorage* storage, SuspiciousTracker* tracker) {
    int size = 0;
    // 1. Get stats from storage (from ranking.h)
    UserStats* stats = buildUserStats(storage, &size);
    if (!stats || size == 0) return;

    // 2. Sort stats to build a balanced tree (from ranking.h)
    quickSort(stats, 0, size - 1);

    // 3. Build the BST (from classification_tree.h)
    ClassificationTree tree;
    initClassificationTree(&tree);
    tree.root = buildBalancedBSTFromUserStats(stats, 0, size - 1);

    // 4. Classify and print (thresholds: normal=2, suspicious=5, attack=10)
    printf("\n--- User Classification Tree ---\n");
    classifyUsers(tree.root, tracker, 2, 5, 10);
    printClassificationTree(tree.root);

    // Cleanup
    freeClassificationTree(tree.root);
    free(stats);
}

void runAttackGraph(AttackGraph *graph, Blacklist *bl) {
    (void)bl;

    if (!graph || graph->numNodes <= 1) {
        printf("\n[!] Attack Graph is empty or insufficient.\n");
        return;
    }

    int totalEdges = 0;
    for (int i = 0; i < graph->numNodes; i++) {
        AdjNode *curr = graph->nodes[i].adjList;
        while (curr) {
            totalEdges++;
            curr = curr->next;
        }
    }

    int undirectedEdges = totalEdges / 2;
    int maxEdges = graph->numNodes * (graph->numNodes - 1) / 2;

    printf("\n=== ATTACK GRAPH INTEGRITY CHECK ===\n");
    printf("Total Nodes (Users): %d\n", graph->numNodes);
    printf("Total Edges (Shared Risks): %d\n", undirectedEdges);
    printf("Density: %.2f%%\n",
           maxEdges ? ((float)undirectedEdges / maxEdges) * 100.0f : 0.0f);
    printf("------------------------------------\n");

    printf("\n%-20s | %-10s | %-18s\n", "Username", "Reach", "Risk Level");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < graph->numNodes; i++) {
        int reach = bfsSpreadCount(graph, i);
        if (reach < 0) reach = 0;

        float riskPercent = ((float)reach / graph->numNodes) * 100.0f;

        const char *riskLevel = "Low";
        if (riskPercent > 70.0f)      riskLevel = "CRITICAL";
        else if (riskPercent > 40.0f) riskLevel = "High";
        else if (riskPercent > 15.0f) riskLevel = "Medium";

        printf("%-20s | %-10d | %-12s (%.1f%%)\n",
               graph->nodes[i].username,
               reach,
               riskLevel,
               riskPercent);
    }

    printf("--------------------------------------------------\n");
    printf("[+] Graph traversal completed successfully.\n");
}