// advanced_main.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "advanced_cli.h"
#include "../modules/1- arrays_linkedlist/storage.h"
#include "../modules/2- stack/suspicious_stack.h"
#include "../modules/3- queue/login_queue.h"
#include "../modules/4- searching/blacklist.h"
#include "../modules/5- sorting/ranking.h"
#include "../modules/6- trees/classification_tree.h"
#include "../modules/7- graphs/attack_graph.h"
#include "benchmarking/benchmarking.h"

int main() {
    print_exploit_banner();
    show_loading_bar();

    const char* filename = "integration/realistic_login_dataset.csv";

    printf("=== Advanced Monitoring App ===\n");

    // ---------- STORAGE ----------
    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, filename);

    // ---------- SUSPICIOUS TRACKER ----------
    SuspiciousTracker tracker;
    int suspiciousThreshold = 5;
    initSuspiciousTracker(&tracker, suspiciousThreshold);
    buildUserStacks(&tracker, &storage);

    // ---------- LOGIN QUEUES ----------
    LoginQueue normalQ, highRiskQ;
    initQueue(&normalQ);
    initQueue(&highRiskQ);
    processLoginQueues(&storage, &tracker, &normalQ, &highRiskQ);

    // ---------- BLACKLIST ----------
    Blacklist bl;
    int blacklistThreshold = 12;
    initBlacklist(&bl);
    populateBlacklist(&bl, &tracker, blacklistThreshold);

    // ---------- ATTACK GRAPH ----------
    AttackGraph graph;
    initAttackGraph(&graph);
    buildAttackGraphFromStorage(&graph, &storage, &bl, 5, 300);

    // ---------- ENTER ADVANCED CLI ----------

    int mainChoice = -1;
    while (mainChoice != 0) {
        print_help_guide();  // From advanced_cli.c
        printf("Enter choice: ");
        if (scanf("%d", &mainChoice) != 1) {
            while (getchar() != '\n'); // flush invalid input
            printf("Invalid input!\n");
            continue;
        }

        switch (mainChoice) {
            case 1: menu_module_storage(&storage); break;
            case 2: menu_module_stacks(&tracker); break;
            case 3: menu_module_queues(&normalQ); break;
            case 4: menu_module_search(&storage, &tracker, &bl); break;
            case 5: menu_module_sorting(&storage); break;
            case 6: menu_module_trees(&storage, &tracker); break;
            case 7: menu_module_graph(&graph); break;
            case 8: menu_module_benchmarks(); break;
            case 0: printf("Exiting Advanced CLI...\n"); break;
            default: printf("Invalid choice!\n"); break;
        }
    }

    // ---------- CLEANUP ----------
    freeStorage(&storage);
    freeBlacklist(&bl);
    freeAttackGraph(&graph);

    return 0;
}