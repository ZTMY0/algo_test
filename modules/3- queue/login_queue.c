#include "login_queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------------- Core Queue Operations ----------------

void initQueue(LoginQueue* q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

int isQueueEmpty(LoginQueue* q) {
    return (q->size == 0);
}

void enqueue(LoginQueue* q, LoginRecord record) {
    QueueNode* node = (QueueNode*)malloc(sizeof(QueueNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    node->record = record;
    node->next = NULL;

    if (q->rear) {
        q->rear->next = node;
    } else {
        q->front = node;
    }
    q->rear = node;
    q->size++;
}

int dequeue(LoginQueue* q, LoginRecord* out) {
    if (isQueueEmpty(q)) return 0;
    QueueNode* temp = q->front;
    *out = temp->record;
    q->front = temp->next;
    if (!q->front) q->rear = NULL;
    free(temp);
    q->size--;
    return 1;
}

// ---------------- High-Risk Detection ----------------

int isHighRisk(LoginRecord* record, SuspiciousTracker* tracker) {
    int index = findUserStackIndex(tracker, record->username);
    if (index == -1) return 0;  // User not found

    UserStack* stack = &tracker->stacks[index];
    return stack->suspicious;  // suspicious flag updated in module 2
}

// ---------------- Process Queues ----------------

void processLoginQueues(LoginStorage* storage,
                        SuspiciousTracker* tracker,
                        LoginQueue* normalQ,
                        LoginQueue* highRiskQ) {
    initQueue(normalQ);
    initQueue(highRiskQ);

    for (int i = 0; i < storage->arraySize; i++) {
        LoginRecord* rec = &storage->recordsArray[i];
        if (isHighRisk(rec, tracker)) {
            enqueue(highRiskQ, *rec);
        } else {
            enqueue(normalQ, *rec);
        }
    }
}

// ---------------- Print Queue Users ----------------

void printQueueUsers(LoginQueue* q, SuspiciousTracker* tracker, const char* title) {
    printf("\n==== %s ====\n", title);
    printf("Username        | Status     | Last %d login statuses\n", tracker->k);
    printf("------------------------------------------------------\n");

    QueueNode* node = q->front;
    while (node) {
        int index = findUserStackIndex(tracker, node->record.username);
        if (index != -1) {
            UserStack* stack = &tracker->stacks[index];

            printf("%-15s | %-10s | ", stack->username,
                   stack->suspicious ? "SUSPICIOUS" : "SAFE");

            // Print last k statuses
            StackNode* sn = stack->top;
            int count = 0;
            while (sn && count < tracker->k) {
                printf("%s ", sn->status);
                sn = sn->next;
                count++;
            }
            printf("\n");
        }
        node = node->next;
    }
}