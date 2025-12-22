#include "ranking.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

UserStats* buildUserStats(LoginStorage* storage, int* outSize) {
    int capacity = 100;
    UserStats* stats = malloc(capacity * sizeof(UserStats));
    int count = 0;

    for (int i = 0; i < storage->arraySize; i++) {
        LoginRecord* rec = &storage->recordsArray[i];
        if (strcmp(rec->status, "FAIL") != 0) continue;

        int found = 0;
        for (int j = 0; j < count; j++) {
            if (strcmp(stats[j].username, rec->username) == 0) {
                stats[j].failedLogins++;
                found = 1;
                break;
            }
        }

        if (!found) {
            if (count >= capacity) {
                capacity *= 2;
                stats = realloc(stats, capacity * sizeof(UserStats));
            }
            strcpy(stats[count].username, rec->username);
            stats[count].failedLogins = 1;
            count++;
        }
    }

    *outSize = count;
    return stats;
}

//  Sorting 
void bubbleSort(UserStats* arr, int n) { // bubble sort
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].failedLogins < arr[j+1].failedLogins) {
                UserStats temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void insertionSort(UserStats* arr, int n) { // insertion sort
    for (int i = 1; i < n; i++) {
        UserStats key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].failedLogins < key.failedLogins) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

int partition(UserStats* arr, int low, int high) { // quick sort helper
    int pivot = arr[high].failedLogins;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].failedLogins >= pivot) {
            i++;
            UserStats temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    UserStats temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;
    return i+1;
}

void quickSort(UserStats* arr, int low, int high) { // quick sort
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

void merge(UserStats* arr, int left, int mid, int right) { // merge helper
    int n1 = mid - left + 1;
    int n2 = right - mid;
    UserStats* L = malloc(n1 * sizeof(UserStats));
    UserStats* R = malloc(n2 * sizeof(UserStats));
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].failedLogins >= R[j].failedLogins) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L); free(R);
}

void mergeSort(UserStats* arr, int left, int right) { // merge sort
    if (left < right) {
        int mid = left + (right-left)/2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid+1, right);
        merge(arr, left, mid, right);
    }
}

// Wrappers for Benchmark 
void bubbleSortWrapper(UserFail* arr, int n) { // bubble sort
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].failCount < arr[j+1].failCount) {
                UserFail temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void insertionSortWrapper(UserFail* arr, int n) { // insertion sort
    for (int i = 1; i < n; i++) {
        UserFail key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].failCount < key.failCount) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

int partitionWrapper(UserFail* arr, int low, int high) {
    int pivot = arr[high].failCount;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].failCount >= pivot) {
            i++;
            UserFail temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    UserFail temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;
    return i+1;
}

void quickSortWrapperRecursive(UserFail* arr, int low, int high) {
    if (low < high) {
        int pi = partitionWrapper(arr, low, high);
        quickSortWrapperRecursive(arr, low, pi-1);
        quickSortWrapperRecursive(arr, pi+1, high);
    }
}

void quickSortWrapper(UserFail* arr, int n) {
    quickSortWrapperRecursive(arr, 0, n-1);
}

void mergeWrapper(UserFail* arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    UserFail* L = malloc(n1 * sizeof(UserFail));
    UserFail* R = malloc(n2 * sizeof(UserFail));
    for (int i = 0; i < n1; i++) L[i] = arr[left+i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid+1+j];
    int i=0, j=0, k=left;
    while(i<n1 && j<n2) {
        if(L[i].failCount >= R[j].failCount) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while(i<n1) arr[k++] = L[i++];
    while(j<n2) arr[k++] = R[j++];
    free(L); free(R);
}

void mergeSortWrapperRecursive(UserFail* arr, int left, int right) {
    if(left<right){
        int mid = left+(right-left)/2;
        mergeSortWrapperRecursive(arr, left, mid);
        mergeSortWrapperRecursive(arr, mid+1, right);
        mergeWrapper(arr, left, mid, right);
    }
}

void mergeSortWrapper(UserFail* arr, int n) {
    mergeSortWrapperRecursive(arr, 0, n-1);
}

// Print 
void printUserStats(UserStats* stats, int size) {
    printf("Username\tFailedLogins\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%d\n", stats[i].username, stats[i].failedLogins);
    }
}


// Show all users sorted by failed logins descending
void showAllFailedUsers(LoginStorage* storage) {
    int numUsers;
    UserStats* stats = buildUserStats(storage, &numUsers);

    if (numUsers == 0) {
        printf("No failed login records.\n");
        free(stats);
        return;
    }

    // Sort descending by failedLogins using quickSort
    quickSort(stats, 0, numUsers - 1);

    printf("\n=== USERS BY FAILED LOGINS ===\n");
    printf("Username\tFailedLogins\n");
    for (int i = 0; i < numUsers; i++) {
        printf("%s\t%d\n", stats[i].username, stats[i].failedLogins);
    }

    free(stats);
}

// Show failed logins only for blacklisted users
void showFailedUsersForBlacklist(LoginStorage* storage, char** blacklist, int numBlacklisted) {
    int numUsers;
    UserStats* stats = buildUserStats(storage, &numUsers);

    if (numUsers == 0) {
        printf("No failed login records.\n");
        free(stats);
        return;
    }

    // Filter only blacklisted users
    UserStats* filtered = malloc(numUsers * sizeof(UserStats));
    int filteredCount = 0;

    for (int i = 0; i < numUsers; i++) {
        for (int j = 0; j < numBlacklisted; j++) {
            if (strcmp(stats[i].username, blacklist[j]) == 0) {
                filtered[filteredCount++] = stats[i];
                break;
            }
        }
    }

    if (filteredCount == 0) {
        printf("No failed logins for blacklisted users.\n");
        free(stats);
        free(filtered);
        return;
    }

    // Sort descending by failedLogins
    quickSort(filtered, 0, filteredCount - 1);

    printf("\n=== BLACKLISTED USERS BY FAILED LOGINS ===\n");
    printf("Username\tFailedLogins\n");
    for (int i = 0; i < filteredCount; i++) {
        printf("%s\t%d\n", filtered[i].username, filtered[i].failedLogins);
    }

    free(stats);
    free(filtered);
}