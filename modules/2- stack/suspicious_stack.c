#include "suspicious_stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------------- Initialization ----------------

void initUserStack(UserStack* stack, const char* username) {
    strcpy(stack->username, username);
    stack->top = NULL;
    stack->count = 0;
    stack->suspicious = 0;
    stack->consecutiveFails = 0;
    stack->maxConsecutiveFails = 0;
    stack->trackerK = 0; // will be set when added to tracker
}

void initSuspiciousTracker(SuspiciousTracker* tracker, int k) {
    tracker->stacks = NULL;
    tracker->numUsers = 0;
    tracker->capacity = 0;
    tracker->k = k;
}

// ---------------- Stack Operations ----------------

void pushStatus(UserStack* stack, const char* status) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    strcpy(newNode->status, status);
    newNode->next = stack->top;
    stack->top = newNode;
    stack->count++;

    // Update consecutive FAILs streak
    if (strcmp(status, "FAIL") == 0) {
        stack->consecutiveFails++;
        if (stack->consecutiveFails > stack->maxConsecutiveFails)
            stack->maxConsecutiveFails = stack->consecutiveFails;

        if (stack->consecutiveFails >= stack->trackerK) {
            stack->suspicious = 1;
        }
    } else {
        stack->consecutiveFails = 0;
    }
}

void popStatus(UserStack* stack) {
    if (stack->top == NULL) return;
    StackNode* temp = stack->top;
    stack->top = stack->top->next;
    free(temp);
    stack->count--;
}

// ---------------- Suspicion Check ----------------

int checkSuspicious(UserStack* stack) {
    return stack->suspicious;
}

// ---------------- Find or Create Stack ----------------

int findUserStackIndex(SuspiciousTracker* tracker, const char* username) {
    for (int i = 0; i < tracker->numUsers; i++) {
        if (strcmp(tracker->stacks[i].username, username) == 0)
            return i;
    }
    return -1;
}

void addNewUserStack(SuspiciousTracker* tracker, const char* username) {
    if (tracker->numUsers == tracker->capacity) {
        int newCapacity = (tracker->capacity == 0) ? 4 : tracker->capacity * 2;
        UserStack* newStacks = realloc(tracker->stacks, newCapacity * sizeof(UserStack));
        if (!newStacks) {
            fprintf(stderr, "Memory allocation failed!\n");
            exit(1);
        }
        tracker->stacks = newStacks;
        tracker->capacity = newCapacity;
    }

    initUserStack(&tracker->stacks[tracker->numUsers], username);
    tracker->stacks[tracker->numUsers].trackerK = tracker->k;
    tracker->numUsers++;
}

// ---------------- Build from Login Storage ----------------

void buildUserStacks(SuspiciousTracker* tracker, LoginStorage* storage) {
    for (int i = 0; i < storage->arraySize; i++) {
        LoginRecord* rec = &storage->recordsArray[i];

        int index = findUserStackIndex(tracker, rec->username);
        if (index == -1) {
            addNewUserStack(tracker, rec->username);
            index = tracker->numUsers - 1;
        }

        UserStack* stack = &tracker->stacks[index];
        pushStatus(stack, rec->status);

        // Maintain sliding stack size if needed
        while (stack->count > tracker->k) {
            popStatus(stack);
        }
    }
}

// ---------------- Print Suspicious Users ----------------

void printSuspiciousUsers(SuspiciousTracker* tracker) {
    printf("\n==== Suspicious Users (k = %d) ====\n", tracker->k);

    int found = 0;
    for (int i = 0; i < tracker->numUsers; i++) {
        UserStack* stack = &tracker->stacks[i];
        printf("%-15s | %s | Last %d logins considered\n",
               stack->username,
               stack->suspicious ? "SUSPICIOUS" : "SAFE",
               stack->count);

        StackNode* node = stack->top;
        printf("      Last statuses: ");
        while (node) {
            printf("%s ", node->status);
            node = node->next;
        }
        printf("\n");

        if (stack->suspicious) found = 1;
    }

    if (!found) {
        printf("No suspicious users detected.\n");
    }
}

// ---------------- Explain Why Suspicious ----------------

const char* getSuspiciousReason(UserStack* stack) {
    static char reason[256];
    snprintf(reason, sizeof(reason),
             "Longest consecutive FAILs streak: %d (threshold k = %d)",
             stack->maxConsecutiveFails,
             stack->trackerK);
    return reason;
}