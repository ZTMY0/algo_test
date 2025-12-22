#include "blacklist.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initBlacklist(Blacklist* bl) {
    bl->head = NULL;
    bl->size = 0;
}

void addToBlacklist(Blacklist* bl, const char* username) {
    BlacklistNode* newNode = (BlacklistNode*)malloc(sizeof(BlacklistNode));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newNode->username, username);
    newNode->next = bl->head;
    bl->head = newNode;
    bl->size++;
}

int isBlacklistedLinear(Blacklist* bl, const char* username) {
    BlacklistNode* current = bl->head;
    while (current) {
        if (strcmp(current->username, username) == 0)
            return 1;
        current = current->next;
    }
    return 0;
}

static int compareStrings(const void* a, const void* b) {
    return strcmp(*(const char**)a, *(const char**)b);
}

int isBlacklistedBinary(Blacklist* bl, const char* username) {
    if (!bl || bl->size == 0) return 0;

    char** array = (char**)malloc(bl->size * sizeof(char*));
    if (!array) return 0;

    BlacklistNode* curr = bl->head;
    for (int i = 0; i < bl->size; i++) {
        array[i] = curr->username;
        curr = curr->next;
    }

    qsort(array, bl->size, sizeof(char*), compareStrings);

    int low = 0;
    int high = bl->size - 1;
    int found = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(username, array[mid]);

        if (cmp == 0) {
            found = 1;
            break;
        } else if (cmp < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    free(array);
    return found;
}

void populateBlacklist(Blacklist* bl, SuspiciousTracker* tracker, int threshold) {
    for (int i = 0; i < tracker->numUsers; i++) {
        UserStack* stack = &tracker->stacks[i];
        if (stack->maxConsecutiveFails >= threshold) {
            addToBlacklist(bl, stack->username);
        }
    }
}

void freeBlacklist(Blacklist* bl) {
    BlacklistNode* current = bl->head;
    while (current) {
        BlacklistNode* temp = current;
        current = current->next;
        free(temp);
    }
    bl->head = NULL;
    bl->size = 0;
}

int isUserOrIPBlacklisted(Blacklist* blacklist, const char* usernameOrIP) {
    if (!blacklist || !usernameOrIP) return 0;
    BlacklistNode* curr = blacklist->head;
    while (curr) {
        if (strcmp(curr->username, usernameOrIP) == 0) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}