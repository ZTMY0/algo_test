#ifndef BLACKLIST_H
#define BLACKLIST_H

#include "../1- arrays_linkedlist/storage.h"
#include "../2- stack/suspicious_stack.h"

// ---------------- Blacklist Node ----------------

typedef struct BlacklistNode {
    char username[64];
    struct BlacklistNode* next;
} BlacklistNode;

// ---------------- Blacklist ----------------

typedef struct {
    BlacklistNode* head;
    int size;
} Blacklist;

// ---------------- Core Operations ----------------

void initBlacklist(Blacklist* bl);
void addToBlacklist(Blacklist* bl, const char* username);
int isBlacklistedLinear(Blacklist* bl, const char* username); // simple linear search
int isBlacklistedBinary(Blacklist* bl, const char* username); // optional if we sort
void populateBlacklist(Blacklist* bl, SuspiciousTracker* tracker, int threshold);
int isUserOrIPBlacklisted(Blacklist* blacklist, const char* usernameOrIP);
void freeBlacklist(Blacklist* bl);

#endif