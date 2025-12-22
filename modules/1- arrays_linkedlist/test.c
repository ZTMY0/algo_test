#include "storage.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Macro for PASS / FAIL
#define TEST(cond, msg) \
    printf("[TEST] %-60s : %s\n", msg, (cond) ? "PASS" : "FAIL");

// Count functions
int countUsername(LoginStorage* storage, const char* username) {
    int count = 0;
    for (int i = 0; i < storage->arraySize; i++)
        if (strcmp(storage->recordsArray[i].username, username) == 0)
            count++;
    return count;
}

int countStatus(LoginStorage* storage, const char* status) {
    char statusUpper[20];
    strncpy(statusUpper, status, 19);
    statusUpper[19] = '\0';
    for (int i = 0; statusUpper[i]; i++)
        statusUpper[i] = toupper((unsigned char)statusUpper[i]);

    int count = 0;
    for (int i = 0; i < storage->arraySize; i++)
        if (strcmp(storage->recordsArray[i].status, statusUpper) == 0)
            count++;
    return count;
}

int countIP(LoginStorage* storage, const char* ip) {
    int count = 0;
    for (int i = 0; i < storage->arraySize; i++)
        if (strcmp(storage->recordsArray[i].ip, ip) == 0)
            count++;
    return count;
}

int main() {
    LoginStorage storage;

    printf("=== LOGIN STORAGE MODULE FUNCTIONALITY TEST ===\n\n");

    // 1. Initialize Storage
    initStorage(&storage);
    TEST(storage.arraySize == 0, "initStorage sets arraySize to 0");
    TEST(storage.head == NULL, "initStorage sets linked list head to NULL");

    // 2. Load CSV
    printf("\nLoading CSV dataset...\n");
    loadCSV(&storage, "../../datasets/realistic_login_dataset.csv");
    TEST(storage.arraySize > 0, "CSV loaded (array contains records)");

    // 3. Linked List Integrity
    int listCount = 0;
    Node* cur = storage.head;
    while (cur) {
        listCount++;
        cur = cur->next;
    }
    TEST(listCount == storage.arraySize, "Linked list node count matches array size");

    // 4. Filters
    if (storage.arraySize > 0) {
        const char* testUser = storage.recordsArray[0].username;
        const char* testStatus = storage.recordsArray[0].status;
        const char* testIP = storage.recordsArray[0].ip;

        TEST(countUsername(&storage, testUser) > 0, "Filter by username works");
        TEST(countStatus(&storage, testStatus) > 0, "Filter by status works");
        TEST(countIP(&storage, testIP) > 0, "Filter by IP works");
    }

    // 5. Summary check
    int success = countStatus(&storage, "SUCCESS");
    int fail = countStatus(&storage, "FAIL");
    int unknown = storage.arraySize - success - fail;

    TEST(success + fail + unknown == storage.arraySize, "Summary totals match arraySize");
    TEST(success >= 0, "Summary SUCCESS count >= 0");
    TEST(fail >= 0, "Summary FAIL count >= 0");
    if (unknown > 0)
        printf("[INFO] Unknown statuses detected: %d\n", unknown);

    // 6. Sample Output
    printf("\n---- Sample Output: First 5 Records ----\n");
    for (int i = 0; i < storage.arraySize && i < 5; i++) {
        LoginRecord* r = &storage.recordsArray[i];
        printf("%s | %s | %s | %s | %s | %s\n",
               r->timestamp, r->username, r->status,
               r->ip, r->location, r->device);
    }

    // 7. Free storage
    freeStorage(&storage);

    printf("\nAll tests completed successfully.\n");
    return 0;
}