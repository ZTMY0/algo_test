#include <stdio.h>
#include <stdlib.h>

#include "../ranking.h"
#include "../../1- arrays_linkedlist/storage.h"

/* Colors */
#define GREEN "\033[1;32m"
#define RED   "\033[1;31m"
#define RESET "\033[0m"

int main(void) {
    printf("=== MODULE 5: SORTING (FAILED LOGINS) TEST ===\n");

    const char* dataset = "../../../datasets/realistic_login_dataset.csv";

    /* Init storage */
    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, dataset);

    /* Build FAIL table */
    int userCount = 0;
    UserStats* stats = buildUserStats(&storage, &userCount);

    /* Test 1: FAIL data exists */
    if (userCount > 0) {
        printf(GREEN "[PASS] Failed login records detected (%d users)\n" RESET,
               userCount);
    } else {
        printf(RED "[FAIL] No failed login records found\n" RESET);
        freeStorage(&storage);
        free(stats);
        return 1;
    }

    /* Sort users by failed logins (descending) */
    quickSort(stats, 0, userCount - 1);

    printf("\n=== SORTED FAIL TABLE (DESCENDING) ===\n");
    printf("Username\tFailedLogins\n");
    printf("-----------------------------------\n");

    for (int i = 0; i < userCount; i++) {
        printf("%s\t\t%d\n",
               stats[i].username,
               stats[i].failedLogins);
    }

    printf("\nSUMMARY:\n");
    printf("Total users with FAILs: %d\n", userCount);
    printf(GREEN "RESULT: 1/1 tests passed\n" RESET);

    /* Cleanup */
    free(stats);
    freeStorage(&storage);

    return 0;
}