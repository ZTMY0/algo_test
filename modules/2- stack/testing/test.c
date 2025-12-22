#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../1- arrays_linkedlist/storage.h"
#include "../suspicious_stack.h"

/* ANSI Colors */
#define GREEN  "\033[0;32m"
#define RED    "\033[0;31m"
#define YELLOW "\033[0;33m"
#define CYAN   "\033[0;36m"
#define RESET  "\033[0m"

int main() {
    const char* dataset = "../../../datasets/realistic_login_dataset.csv";

    printf("%s=== MODULE 2: SUSPICIOUS STACK TEST ===%s\n", CYAN, RESET);

    // Load data
    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, dataset);

    // Build suspicious tracker with threshold k = 5
    SuspiciousTracker tracker;
    int k = 5;
    initSuspiciousTracker(&tracker, k);
    buildUserStacks(&tracker, &storage);

    printf("\n%-15s | %-11s | %-20s | %s\n", "Username", "Status", "Last statuses", "Explanation");
    printf("------------------------------------------------------------------------------------\n");

    for (int i = 0; i < tracker.numUsers; i++) {
        UserStack* stack = &tracker.stacks[i];

        const char* status = checkSuspicious(stack) ? "SUSPICIOUS" : "SAFE";
        const char* color = checkSuspicious(stack) ? RED : GREEN;

        // Print last k statuses in order (top of stack first)
        StackNode* node = stack->top;
        char statuses[256] = {0};
        while (node) {
            strcat(statuses, node->status);
            strcat(statuses, " ");
            node = node->next;
        }

        // Print user info
        printf("%s%-15s%s | %-11s | %-20s | %s\n",
               color, stack->username, RESET,
               status,
               statuses,
               checkSuspicious(stack) ? getSuspiciousReason(stack) : "");
    }

    // Cleanup
    for (int i = 0; i < tracker.numUsers; i++) {
        StackNode* node = tracker.stacks[i].top;
        while (node) {
            StackNode* tmp = node;
            node = node->next;
            free(tmp);
        }
    }
    free(tracker.stacks);
    freeStorage(&storage);

    return 0;
}