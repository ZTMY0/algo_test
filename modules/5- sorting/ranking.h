#ifndef RANKING_H
#define RANKING_H

#include "../1- arrays_linkedlist/storage.h"

typedef struct {
    char username[50];
    int failedLogins;
} UserStats;

typedef struct {
    char username[50];
    int failCount;
} UserFail;

// Build stats from LoginStorage
UserStats* buildUserStats(LoginStorage* storage, int* outSize);

// Sorting algorithms (original, for UserStats)
void bubbleSort(UserStats* arr, int n);
void insertionSort(UserStats* arr, int n);
void quickSort(UserStats* arr, int low, int high);
void mergeSort(UserStats* arr, int left, int right);

// Sorting wrappers (for benchmark, work on UserFail*)
void bubbleSortWrapper(UserFail* arr, int n);
void insertionSortWrapper(UserFail* arr, int n);
void quickSortWrapper(UserFail* arr, int n);
void mergeSortWrapper(UserFail* arr, int n);


// Show all users sorted by failed logins descending
void showAllFailedUsers(LoginStorage* storage);
void showFailedUsersForBlacklist(LoginStorage* storage, char** blacklistedUsers, int numBlacklisted);

// Print stats
void printUserStats(UserStats* stats, int size);

#endif