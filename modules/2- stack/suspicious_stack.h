#ifndef SUSPICIOUS_STACK_H
#define SUSPICIOUS_STACK_H

#include "../1- arrays_linkedlist/storage.h"

// ---------------- Stack Node ----------------
typedef struct StackNode {
    char status[16];
    struct StackNode* next;
} StackNode;

// ---------------- User Stack ----------------
typedef struct UserStack {
    char username[50];
    StackNode* top;
    int count;               // current stack size
    int suspicious;          // 1 if user ever suspicious
    int consecutiveFails;    // current FAIL streak
    int maxConsecutiveFails; // longest streak of consecutive FAILs
    int trackerK;            // reference k for this user
} UserStack;

// ---------------- Suspicious Tracker ----------------
typedef struct {
    UserStack* stacks;
    int numUsers;
    int capacity;
    int k; // consecutive FAIL threshold
} SuspiciousTracker;

// ---------------- Core Functions ----------------
void initUserStack(UserStack* stack, const char* username);
void initSuspiciousTracker(SuspiciousTracker* tracker, int k);

// Stack Operations
void pushStatus(UserStack* stack, const char* status);
void popStatus(UserStack* stack);

// Check if user is suspicious
int checkSuspicious(UserStack* stack);

// Find or Create User Stack
int findUserStackIndex(SuspiciousTracker* tracker, const char* username);
void addNewUserStack(SuspiciousTracker* tracker, const char* username);

// Build stacks from login storage
void buildUserStacks(SuspiciousTracker* tracker, LoginStorage* storage);

// Print users with explanation
void printSuspiciousUsers(SuspiciousTracker* tracker);

// New function to explain reason for suspicion
const char* getSuspiciousReason(UserStack* stack);

#endif