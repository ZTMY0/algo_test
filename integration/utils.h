#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

/* Module Header Includes */
#include "../modules/1- arrays_linkedlist/storage.h"
#include "../modules/2- stack/suspicious_stack.h"
#include "../modules/3- queue/login_queue.h"
#include "../modules/4- searching/blacklist.h"
#include "../modules/5- sorting/ranking.h"
#include "../modules/6- trees/classification_tree.h"
#include "../modules/7- graphs/attack_graph.h"

/* ---------------- CLI & UI ---------------- */

void printMenu();

/* ---------------- Module 1: Storage ---------------- */

void showFirstRecords(LoginStorage* storage, int limit);

/* ---------------- Module 2: Stacks ---------------- */

// Renamed to match the implementation in utils.c
void visualizeSuspiciousStacks(SuspiciousTracker* tracker);

/* ---------------- Module 4: Blacklist ---------------- */

void showBlacklist(Blacklist* bl);
void searchBlacklist(Blacklist* bl, const char* entry);

/* ---------------- Module 6: Classification ---------------- */

void runUserClassification(LoginStorage* storage, SuspiciousTracker* tracker);

/* ---------------- Module 7: Graphs ---------------- */

void runAttackGraph(AttackGraph* graph, Blacklist* bl);

#endif