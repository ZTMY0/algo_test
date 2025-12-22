#include "attack_graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static time_t parseTimestampOnce(const char *ts) {
    struct tm t = {0};
    strptime(ts, "%Y-%m-%d %H:%M:%S", &t);
    return mktime(&t);
}

void initAttackGraph(AttackGraph *graph) {
    graph->capacity = 50;
    graph->numNodes = 0;
    graph->nodes = malloc(graph->capacity * sizeof(GraphNode));
}

void freeAttackGraph(AttackGraph *graph) {
    for (int i = 0; i < graph->numNodes; i++) {
        AdjNode *cur = graph->nodes[i].adjList;
        while (cur) {
            AdjNode *tmp = cur;
            cur = cur->next;
            free(tmp);
        }
    }
    free(graph->nodes);
}

int findOrAddUserNode(AttackGraph *graph, const char *username) {
    for (int i = 0; i < graph->numNodes; i++) {
        if (strcmp(graph->nodes[i].username, username) == 0)
            return i;
    }
    if (graph->numNodes >= graph->capacity) {
        graph->capacity *= 2;
        graph->nodes = realloc(graph->nodes,
                               graph->capacity * sizeof(GraphNode));
    }
    strcpy(graph->nodes[graph->numNodes].username, username);
    graph->nodes[graph->numNodes].adjList = NULL;
    return graph->numNodes++;
}

void addEdge(AttackGraph *graph, int u, int v) {
    if (u == v) return;

    AdjNode *node = graph->nodes[u].adjList;
    while (node) {
        if (node->userIndex == v) return;
        node = node->next;
    }

    AdjNode *n1 = malloc(sizeof(AdjNode));
    n1->userIndex = v;
    n1->next = graph->nodes[u].adjList;
    graph->nodes[u].adjList = n1;

    AdjNode *n2 = malloc(sizeof(AdjNode));
    n2->userIndex = u;
    n2->next = graph->nodes[v].adjList;
    graph->nodes[v].adjList = n2;
}

void buildAttackGraphFromStorage(AttackGraph *graph,
                                 LoginStorage *storage,
                                 Blacklist *blacklist,
                                 int failedThreshold,
                                 int deltaT) {
    int n = storage->arraySize;
    time_t *timestamps = malloc(n * sizeof(time_t));
    int *failedCounts = calloc(n, sizeof(int));
    int *blackFlags = calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        timestamps[i] = parseTimestampOnce(storage->recordsArray[i].timestamp);
        blackFlags[i] =
            isUserOrIPBlacklisted(blacklist, storage->recordsArray[i].username) ||
            isUserOrIPBlacklisted(blacklist, storage->recordsArray[i].ip);
    }

    for (int i = 0; i < n; i++) {
        if (strcmp(storage->recordsArray[i].status, "FAIL") != 0)
            continue;
        for (int j = 0; j < n; j++) {
            if (strcmp(storage->recordsArray[i].username,
                       storage->recordsArray[j].username) == 0) {
                failedCounts[j]++;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        LoginRecord *r1 = &storage->recordsArray[i];
        int u1 = findOrAddUserNode(graph, r1->username);

        for (int j = i + 1; j < n; j++) {
            LoginRecord *r2 = &storage->recordsArray[j];

            if (strcmp(r1->ip, r2->ip) != 0)
                continue;
            if (strcmp(r1->username, r2->username) == 0)
                continue;

            int u2 = findOrAddUserNode(graph, r2->username);

            int failedCond =
                failedCounts[i] >= failedThreshold ||
                failedCounts[j] >= failedThreshold;
            int timeCond =
                abs((int)difftime(timestamps[i], timestamps[j])) <= deltaT;

            if (blackFlags[i] || blackFlags[j] || failedCond || timeCond) {
                addEdge(graph, u1, u2);
            }
        }
    }

    free(timestamps);
    free(failedCounts);
    free(blackFlags);
}

void bfsAttackSpread(AttackGraph *graph, Blacklist *blacklist) {
    int *visited = calloc(graph->numNodes, sizeof(int));
    int *queue = malloc(graph->numNodes * sizeof(int));
    int front = 0, rear = 0;

    for (BlacklistNode *bl = blacklist->head; bl; bl = bl->next) {
        for (int i = 0; i < graph->numNodes; i++) {
            if (strcmp(graph->nodes[i].username, bl->username) == 0 &&
                !visited[i]) {

                visited[i] = 1;
                queue[rear++] = i;

                while (front < rear) {
                    int curr = queue[front++];
                    for (AdjNode *n = graph->nodes[curr].adjList; n; n = n->next) {
                        if (!visited[n->userIndex]) {
                            visited[n->userIndex] = 1;
                            queue[rear++] = n->userIndex;
                        }
                    }
                }
            }
        }
    }

    free(queue);
    free(visited);
}

static void dfsVisit(AttackGraph *graph, int u, int *visited) {
    visited[u] = 1;
    for (AdjNode *n = graph->nodes[u].adjList; n; n = n->next) {
        if (!visited[n->userIndex])
            dfsVisit(graph, n->userIndex, visited);
    }
}

void dfsAttackSpread(AttackGraph *graph, Blacklist *blacklist) {
    int *visited = calloc(graph->numNodes, sizeof(int));
    for (BlacklistNode *bl = blacklist->head; bl; bl = bl->next) {
        for (int i = 0; i < graph->numNodes; i++) {
            if (strcmp(graph->nodes[i].username, bl->username) == 0 &&
                !visited[i]) {
                dfsVisit(graph, i, visited);
            }
        }
    }
    free(visited);
}

void printAttackGraph(AttackGraph *graph) {
    if (!graph) return;
    printf("Nodes: %d\n", graph->numNodes);
    int edgeCount = 0;
    for (int i = 0; i < graph->numNodes; i++) {
        AdjNode *cur = graph->nodes[i].adjList;
        while (cur) { edgeCount++; cur = cur->next; }
    }
    printf("Edges: %d\n", edgeCount / 2);
}

int findNodeIndex(AttackGraph *graph, const char *username) {
    for (int i = 0; i < graph->numNodes; i++)
        if (strcmp(graph->nodes[i].username, username) == 0)
            return i;
    return -1;
}

int bfsSpreadCount(AttackGraph *graph, int startIdx) {
    int count = 0;
    int *visited = calloc(graph->numNodes, sizeof(int));
    int *queue = malloc(graph->numNodes * sizeof(int));
    int front = 0, rear = 0;

    visited[startIdx] = 1;
    queue[rear++] = startIdx;

    while (front < rear) {
        int u = queue[front++];
        count++;
        for (AdjNode *n = graph->nodes[u].adjList; n; n = n->next) {
            if (!visited[n->userIndex]) {
                visited[n->userIndex] = 1;
                queue[rear++] = n->userIndex;
            }
        }
    }

    free(queue);
    free(visited);
    return count;
}

static void dfsCountVisit(AttackGraph *graph, int u, int *visited, int *count) {
    visited[u] = 1;
    (*count)++;
    for (AdjNode *n = graph->nodes[u].adjList; n; n = n->next) {
        if (!visited[n->userIndex])
            dfsCountVisit(graph, n->userIndex, visited, count);
    }
}

int dfsSpreadCount(AttackGraph *graph, int startIdx) {
    int count = 0;
    int *visited = calloc(graph->numNodes, sizeof(int));
    dfsCountVisit(graph, startIdx, visited, &count);
    free(visited);
    return count;
}
