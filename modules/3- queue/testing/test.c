#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../1- arrays_linkedlist/storage.h"
#include "../../2- stack/suspicious_stack.h"
#include "../login_queue.h"

// ANSI Colors for testing output
#define GREEN  "\033[0;32m"
#define RED    "\033[0;31m"
#define YELLOW "\033[0;33m"
#define CYAN   "\033[0;36m"
#define RESET  "\033[0m"

// Test Tracker
typedef struct {
    int total;
    int passed;
} TestResults;

void check(TestResults* r, int ok, const char* title, const char* explain) {
    r->total++;
    if (ok) {
        r->passed++;
        printf(" [%sPASS%s] %s\n", GREEN, RESET, title);
    } else {
        printf(" [%sFAIL%s] %s\n", RED, RESET, title);
    }
    printf("        %s\n", explain);
}

// Print first N users of a queue with statuses
void printQueueUsersTest(LoginQueue* q, SuspiciousTracker* tracker, const char* title, int maxUsers) {
    printf("\n%s[QUEUE] %s%s\n", CYAN, title, RESET);
    printf(" Username        | Status\n");
    printf("-------------------------\n");

    QueueNode* node = q->front;
    int count = 0;

    while (node && count < maxUsers) {
        int idx = findUserStackIndex(tracker, node->record.username);
        if (idx != -1) {
            UserStack* stack = &tracker->stacks[idx];
            printf(" %-15s | %s\n",
                   stack->username,
                   stack->suspicious ? "SUSPICIOUS" : "SAFE");
        } else {
            printf(" %-15s | %s\n", node->record.username, "UNKNOWN");
        }
        node = node->next;
        count++;
    }

    if (count == 0)
        printf(" <Queue is empty>\n");
}

int main() {
    const char* dataset = "../../../datasets/realistic_login_dataset.csv";

    printf("%s=== MODULE 3: LOGIN QUEUES TEST ===%s\n", CYAN, RESET);

    // Load data
    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, dataset);

    // Build suspicious stacks
    SuspiciousTracker tracker;
    initSuspiciousTracker(&tracker, 5);  // k = 5 for suspicious
    buildUserStacks(&tracker, &storage);

    // Initialize queues
    LoginQueue normalQ, highRiskQ;
    initQueue(&normalQ);
    initQueue(&highRiskQ);
    processLoginQueues(&storage, &tracker, &normalQ, &highRiskQ);

    // Run basic checks
    TestResults r = {0};
    check(&r,
          highRiskQ.size > 0,
          "High-risk queue not empty",
          "Queue contains users who passed the suspicious threshold.");
    check(&r,
          normalQ.size > 0,
          "Normal queue not empty",
          "Queue contains regular login users.");

    // Show queues (first 20 in high-risk)
    printQueueUsersTest(&normalQ, &tracker, "NORMAL LOGIN QUEUE", 20);
    printQueueUsersTest(&highRiskQ, &tracker, "HIGH-RISK LOGIN QUEUE", 20);
    printf("\n%sSUMMARY:%s\n", YELLOW, RESET);
    printf("Total users processed: %d\n", tracker.numUsers);
    printf("High-risk users: %d\n", highRiskQ.size);
    printf("Normal users: %d\n", normalQ.size);


    // Summary
    printf("\n%sRESULT: %d/%d tests passed%s\n",
           (r.passed == r.total) ? GREEN : RED,
           r.passed, r.total, RESET);

    // Cleanup
    freeStorage(&storage);

    return (r.passed == r.total) ? 0 : 1;
}