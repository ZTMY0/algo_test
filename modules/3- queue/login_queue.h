#ifndef LOGIN_QUEUE_H
#define LOGIN_QUEUE_H

#include "../1- arrays_linkedlist/storage.h"
#include "../2- stack/suspicious_stack.h"

// ---------------- Queue Node ----------------
typedef struct QueueNode {
    LoginRecord record;
    struct QueueNode* next;
} QueueNode;

// ---------------- Login Queue ----------------
typedef struct {
    QueueNode* front;
    QueueNode* rear;
    int size;
} LoginQueue;

// ---------------- Core Operations ----------------
void initQueue(LoginQueue* q);
int isQueueEmpty(LoginQueue* q);
void enqueue(LoginQueue* q, LoginRecord record);
int dequeue(LoginQueue* q, LoginRecord* out);

// ---------------- High-Risk Detection ----------------
int isHighRisk(LoginRecord* record, SuspiciousTracker* tracker); 
// Returns 1 if user is currently suspicious (consecutive FAILs >= k_suspicious)

void processLoginQueues(LoginStorage* storage,
                        SuspiciousTracker* tracker,
                        LoginQueue* normalQ,
                        LoginQueue* highRiskQ);
// Processes all logins and fills normal and high-risk queues

void printQueueUsers(LoginQueue* q, SuspiciousTracker* tracker, const char* title);
// Prints all users in the queue with their current suspicious status
// and optionally last k statuses (for interpretation in testing)

#endif