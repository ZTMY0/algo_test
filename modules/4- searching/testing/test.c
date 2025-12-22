#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../1- arrays_linkedlist/storage.h"
#include "../../2- stack/suspicious_stack.h"
#include "../blacklist.h"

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

// Print full blacklist
void printBlacklistTest(Blacklist* bl) {
    printf("\n%s[BLACKLIST]%s\n", CYAN, RESET);
    if (!bl->head) {
        printf(" <Blacklist is empty>\n");
        return;
    }
    printf(" Username\n");
    printf("---------\n");
    BlacklistNode* node = bl->head;
    while (node) {
        printf(" %-10s\n", node->username);
        node = node->next;
    }
}

int main() {
    const char* dataset = "../../../datasets/realistic_login_dataset.csv";

    printf("%s=== MODULE 4: BLACKLIST TEST ===%s\n", CYAN, RESET);

    // Load data
    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, dataset);

    // Build suspicious stacks
    SuspiciousTracker tracker;
    initSuspiciousTracker(&tracker, 5);  // k = 5 for suspicious
    buildUserStacks(&tracker, &storage);

    // Initialize blacklist
    Blacklist bl;
    initBlacklist(&bl);
    populateBlacklist(&bl, &tracker, 10);  // threshold = 10 consecutive fails

    // Run basic checks
    TestResults r = {0};
    check(&r,
          bl.head != NULL,
          "Blacklist populated",
          "Blacklist should contain users exceeding the threshold.");
    
    // Print full blacklist
    printBlacklistTest(&bl);

    printf("\n%sSUMMARY:%s\n", YELLOW, RESET);
    printf("Total users processed: %d\n", tracker.numUsers);
    printf("Total blacklisted users: %d\n", bl.size);

    // Summary
    printf("\n%sRESULT: %d/%d tests passed%s\n",
           (r.passed == r.total) ? GREEN : RED,
           r.passed, r.total, RESET);

    // Cleanup
    // Free suspicious stacks
    for (int i = 0; i < tracker.numUsers; i++) {
        UserStack* stack = &tracker.stacks[i];
        while (stack->top) {
            StackNode* temp = stack->top;
            stack->top = stack->top->next;
            free(temp);
        }
    }
    free(tracker.stacks);

    // Free login storage
    freeStorage(&storage);

    // Free blacklist
    freeBlacklist(&bl);

    return (r.passed == r.total) ? 0 : 1;
}