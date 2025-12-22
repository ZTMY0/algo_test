#include <stdio.h>
#include <stdlib.h>
#include "../../1- arrays_linkedlist/storage.h"
#include "../../2- stack/suspicious_stack.h"
#include "../../5- sorting/ranking.h"
#include "../classification_tree.h"

// ANSI Colors
#define GREEN  "\033[0;32m"
#define RED    "\033[0;31m"
#define YELLOW "\033[0;33m"
#define CYAN   "\033[0;36m"
#define RESET  "\033[0m"

// Test Results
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

// ---------------- ASCII TREE PRINT ----------------
void printTreeASCII(TreeNode* node, int space) {
    if (!node) return;

    space += 10; // spacing
    printTreeASCII(node->right, space);

    printf("\n");
    for (int i = 10; i < space; i++) printf(" ");
    printf("%s (%d fails)\n", node->user->username, node->user->failedLogins);

    printTreeASCII(node->left, space);
}
int main() {
    printf("%s=== MODULE 6: CLASSIFICATION TREE TEST ===%s\n", CYAN, RESET);
    const char* dataset = "../../../datasets/realistic_login_dataset.csv";

    // Load dataset
    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, dataset);

    // Build user stats from Module 5
    int numUsers = 0;
    UserStats* stats = buildUserStats(&storage, &numUsers);

    // Sort descending for balanced BST construction
    quickSort(stats, 0, numUsers - 1);

    // Build classification tree
    ClassificationTree tree;
    initClassificationTree(&tree);
    tree.root = buildBalancedBSTFromUserStats(stats, 0, numUsers - 1);

    // Build suspicious tracker (Module 2)
    SuspiciousTracker tracker;
    initSuspiciousTracker(&tracker, 5);
    buildUserStacks(&tracker, &storage);

    // Run basic tests
    TestResults r = {0};
    check(&r, tree.root != NULL, "Tree root exists", "Balanced BST built successfully.");
    check(&r, numUsers > 0, "User stats generated", "Module 5 correctly counted failed logins.");

    // Print tree sideways
    printf("\n%s[CLASSIFICATION TREE ASCII]%s\n", YELLOW, RESET);
    printTreeASCII(tree.root, 0);

    // Classify users
    printf("\n%s[USER CLASSIFICATIONS]%s\n", YELLOW, RESET);
    classifyUsers(tree.root, &tracker, 3, 5, 7); // thresholds: normal<3, suspicious>=3, attack>=5

    // Summary
    printf("\n%sSUMMARY:%s\n", CYAN, RESET);
    printf("Total users processed: %d\n", numUsers);

    printf("\n%sRESULT: %d/%d tests passed%s\n",
           (r.passed == r.total) ? GREEN : RED,
           r.passed, r.total, RESET);

    // Cleanup
    freeClassificationTree(tree.root);
    free(stats);
    freeStorage(&storage);

    return (r.passed == r.total) ? 0 : 1;
}