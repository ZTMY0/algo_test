#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#include "utils.h"
#include "../modules/1- arrays_linkedlist/storage.h"
#include "../modules/2- stack/suspicious_stack.h"
#include "../modules/3- queue/login_queue.h"
#include "../modules/4- searching/blacklist.h"
#include "../modules/5- sorting/ranking.h"
#include "../modules/6- trees/classification_tree.h"
#include "../modules/7- graphs/attack_graph.h"
#include "benchmarking/benchmarking.h"

// DEBUG HELPERS 

static inline double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

#define DEBUG_STEP(msg)                     \
    do {                                   \
        printf("\n[DEBUG] %s\n", msg);     \
        fflush(stdout);                    \
    } while (0)

#define DEBUG_TIME_BLOCK(label, code)                  \
    do {                                               \
        double __start = now_sec();                    \
        code;                                          \
        double __end = now_sec();                      \
        printf("[TIME] %-35s : %.3f sec\n",            \
               label, __end - __start);                \
        fflush(stdout);                                \
    } while (0)


int main(void) {
    const char* filename = "../datasets/realistic_login_dataset.csv";

    printf("=== Monitoring App (DEBUG MODE) ===\n");
    fflush(stdout);


    LoginStorage storage;
    DEBUG_STEP("Initializing storage");
    DEBUG_TIME_BLOCK("initStorage",
        initStorage(&storage);
    );

    DEBUG_STEP("Loading CSV dataset");
    DEBUG_TIME_BLOCK("loadCSV",
        loadCSV(&storage, filename);
    );

    SuspiciousTracker tracker;
    int suspiciousThreshold = 5;

    DEBUG_STEP("Initializing suspicious tracker");
    DEBUG_TIME_BLOCK("initSuspiciousTracker",
        initSuspiciousTracker(&tracker, suspiciousThreshold);
    );

    DEBUG_STEP("Building user stacks");
    DEBUG_TIME_BLOCK("buildUserStacks",
        buildUserStacks(&tracker, &storage);
    );

    LoginQueue normalQ, highRiskQ;

    DEBUG_STEP("Initializing login queues");
    DEBUG_TIME_BLOCK("initQueue",
        initQueue(&normalQ);
        initQueue(&highRiskQ);
    );

    DEBUG_STEP("Processing login queues");
    DEBUG_TIME_BLOCK("processLoginQueues",
        processLoginQueues(&storage, &tracker, &normalQ, &highRiskQ);
    );

    Blacklist bl;
    int blacklistThreshold = 12;

    DEBUG_STEP("Initializing blacklist");
    DEBUG_TIME_BLOCK("initBlacklist",
        initBlacklist(&bl);
    );

    DEBUG_STEP("Populating blacklist");
    DEBUG_TIME_BLOCK("populateBlacklist",
        populateBlacklist(&bl, &tracker, blacklistThreshold);
    );

    AttackGraph graph;

    DEBUG_STEP("Initializing attack graph");
    DEBUG_TIME_BLOCK("initAttackGraph",
        initAttackGraph(&graph);
    );

    DEBUG_STEP("Building attack graph (EXPENSIVE)");
    DEBUG_TIME_BLOCK("buildAttackGraphFromStorage",
        buildAttackGraphFromStorage(&graph, &storage, &bl, 5, 300);
    );

    printf("\n=== Startup complete. Entering menu ===\n");
    fflush(stdout);

    int choice;
    while (1) {
        printMenu();
        printf("Enter choice: ");
        fflush(stdout);

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input!\n");
            usleep(300000);
            continue;
        }

        switch (choice) {
            case 1: showFirstRecords(&storage, 100); break;
            case 2: {
                char username[50];
                printf("Enter username: ");
                scanf("%49s", username);
                printRecordsByUsername(&storage, username);
                break;
            }
            case 3: {
                char ip[20];
                printf("Enter IP: ");
                scanf("%19s", ip);
                printRecordsByIP(&storage, ip);
                break;
            }
            case 4: {
                char status[20];
                printf("Enter status (SUCCESS / FAIL): ");
                scanf("%19s", status);
                printRecordsByStatus(&storage, status);
                break;
            }
            case 5: printSuspiciousUsers(&tracker); break;
            case 6: visualizeSuspiciousStacks(&tracker); break;
            case 7: printQueueUsers(&highRiskQ, &tracker, "High-Risk Login Queue"); break;
            case 8: {
                LoginRecord rec;
                if (dequeue(&highRiskQ, &rec)) {
                    printf("%s | %s | %s | %s | %s | %s\n",
                           rec.timestamp, rec.username, rec.status,
                           rec.ip, rec.location, rec.device);
                } else {
                    printf("High-risk queue is empty.\n");
                }
                break;
            }
            case 9: showBlacklist(&bl); break;
            case 10: {
                char entry[50];
                printf("Enter username or IP: ");
                scanf("%49s", entry);
                searchBlacklist(&bl, entry);
                break;
            }
            case 11: showAllFailedUsers(&storage); break;
            case 12: runUserClassification(&storage, &tracker); break;
            case 13: runAttackGraph(&graph, &bl); break;
            case 14: runAllBenchmarks(filename, "benchmarking/medium_dataset.csv"); break;
            case 15:
                printf("Cleaning up...\n");
                freeStorage(&storage);
                freeBlacklist(&bl);
                freeAttackGraph(&graph);
                return 0;
            default:
                printf("Invalid choice.\n");
        }

        usleep(300000);
    }

    return 0;
}