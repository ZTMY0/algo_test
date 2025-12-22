#include "benchmarking.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ------------------- Array vs Linked List -------------------
void benchmarkArraysVsLinkedList(const char* insertDataset) {
    printf("\n=== BENCHMARK: Array vs Linked List (Insertion) ===\n");
    printf("[INFO] Array insertion: Amortized O(1) per append, O(n) worst-case for resize\n");
    printf("[INFO] Linked list insertion: O(1) per prepend\n");

    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, insertDataset);

    if (storage.arraySize == 0) {
        printf("[INFO] No records loaded. Skipping benchmark.\n");
        return;
    }

    // --- Array insertion ---
    LoginStorage arrayStorage;
    initStorage(&arrayStorage);
    clock_t start = clock();
    for (int i = 0; i < storage.arraySize; i++) {
        addRecord(&arrayStorage, storage.recordsArray[i]);
    }
    clock_t end = clock();
    double elapsedArray = (double)(end - start)/CLOCKS_PER_SEC;

    // --- Linked list insertion ---
    LoginStorage listStorage;
    initStorage(&listStorage);
    start = clock();
    for (int i = 0; i < storage.arraySize; i++) {
        Node* newNode = malloc(sizeof(Node));
        newNode->data = storage.recordsArray[i];
        newNode->next = listStorage.head;
        listStorage.head = newNode;
        listStorage.arraySize++;
    }
    end = clock();
    double elapsedList = (double)(end - start)/CLOCKS_PER_SEC;

    printf("Array insertion:       %.6f seconds\n", elapsedArray);
    printf("Linked list insertion: %.6f seconds\n", elapsedList);

    // --- Traversal ---
    printf("[INFO] Traversal: Array O(n), Linked List O(n)\n");
    start = clock();
    for (int i=0;i<arrayStorage.arraySize;i++){
        volatile LoginRecord r = arrayStorage.recordsArray[i]; (void)r;
    }
    end = clock();
    double arrayTraversal = (double)(end - start)/CLOCKS_PER_SEC;

    start = clock();
    Node* cur = listStorage.head;
    while(cur){ volatile LoginRecord r = cur->data; (void)r; cur = cur->next; }
    end = clock();
    double listTraversal = (double)(end - start)/CLOCKS_PER_SEC;

    printf("Array traversal:       %.6f seconds\n", arrayTraversal);
    printf("Linked list traversal: %.6f seconds\n", listTraversal);

    // Clean up
    freeStorage(&storage);
    freeStorage(&arrayStorage);
    while(listStorage.head){ Node* tmp = listStorage.head; listStorage.head = listStorage.head->next; free(tmp); }
}

// ------------------- Sorting Algorithms -------------------
void benchmarkAllSorting(const char* sortDataset) {
    printf("\n=== BENCHMARK: Sorting Algorithms ===\n");
    printf("[INFO] Bubble Sort: O(n^2)\n");
    printf("[INFO] Insertion Sort: O(n^2)\n");
    printf("[INFO] Quick Sort: O(n log n) avg, O(n^2) worst-case\n");
    printf("[INFO] Merge Sort: O(n log n)\n");

    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, sortDataset);

    if(storage.arraySize==0){ 
        printf("[INFO] No records loaded.\n"); 
        freeStorage(&storage); 
        return; 
    }

    int numUsers;
    UserStats* stats = buildUserStats(&storage, &numUsers);
    UserStats* copy = malloc(numUsers*sizeof(UserStats));

    clock_t start,end;

    memcpy(copy, stats, numUsers*sizeof(UserStats));
    start=clock(); bubbleSort(copy,numUsers); end=clock();
    printf("Bubble Sort   : %.6f s\n", (double)(end-start)/CLOCKS_PER_SEC);

    memcpy(copy, stats, numUsers*sizeof(UserStats));
    start=clock(); insertionSort(copy,numUsers); end=clock();
    printf("Insertion Sort: %.6f s\n", (double)(end-start)/CLOCKS_PER_SEC);

    memcpy(copy, stats, numUsers*sizeof(UserStats));
    start=clock(); quickSort(copy,0,numUsers-1); end=clock();
    printf("Quick Sort    : %.6f s\n", (double)(end-start)/CLOCKS_PER_SEC);

    memcpy(copy, stats, numUsers*sizeof(UserStats));
    start=clock(); mergeSort(copy,0,numUsers-1); end=clock();
    printf("Merge Sort    : %.6f s\n", (double)(end-start)/CLOCKS_PER_SEC);

    free(stats);
    free(copy);
}

// ------------------- Linear vs Binary Search -------------------
int cmpfunc(const void* a, const void* b) { return strcmp(*(char**)a, *(char**)b); }

void benchmarkLinearVsBinary(const char* searchDataset) {
    printf("\n=== BENCHMARK: Linear vs Binary Search ===\n");
    printf("[INFO] Linear search: O(n)\n");
    printf("[INFO] Binary search: O(log n) on sorted array\n");

    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, searchDataset);

    if (storage.arraySize == 0) {
        printf("[INFO] No records loaded. Skipping benchmark.\n");
        return;
    }

    int numUsers = storage.arraySize;

    char** usernames = malloc(numUsers * sizeof(char*));
    for (int i = 0; i < numUsers; i++) {
        usernames[i] = malloc(strlen(storage.recordsArray[i].username) + 1);
        strcpy(usernames[i], storage.recordsArray[i].username);
    }

    const char* target = usernames[numUsers/2];

    // --- Linear Search ---
    clock_t start = clock();
    int foundLinear = 0;
    for (int i = 0; i < numUsers; i++) {
        if (strcmp(usernames[i], target) == 0) { foundLinear = 1; break; }
    }
    clock_t end = clock();
    double linearTime = (double)(end - start) / CLOCKS_PER_SEC;

    // --- Binary Search ---
    char** sorted = malloc(numUsers * sizeof(char*));
    for (int i = 0; i < numUsers; i++) {
        sorted[i] = malloc(strlen(usernames[i])+1);
        strcpy(sorted[i], usernames[i]);
    }

    qsort(sorted, numUsers, sizeof(char*), cmpfunc);

    start = clock();
    int low = 0, high = numUsers - 1, foundBinary = 0;
    while (low <= high) {
        int mid = (low + high)/2;
        int cmp = strcmp(sorted[mid], target);
        if (cmp == 0) { foundBinary = 1; break; }
        else if (cmp < 0) low = mid + 1;
        else high = mid - 1;
    }
    end = clock();
    double binaryTime = (double)(end - start)/CLOCKS_PER_SEC;

    printf("Linear search time : %.6f s, Found: %s\n", linearTime, foundLinear?"YES":"NO");
    printf("Binary search time : %.6f s, Found: %s\n", binaryTime, foundBinary?"YES":"NO");

    for (int i = 0; i < numUsers; i++) { free(usernames[i]); free(sorted[i]); }
    free(usernames); free(sorted);

    freeStorage(&storage);
}

// ------------------- Run All Benchmarks -------------------
void runAllBenchmarks(const char* insertionDataset, const char* sortSearchDataset) {
    printf("\n=== RUNNING ALL BENCHMARKS ===\n");

    benchmarkArraysVsLinkedList(insertionDataset);    // Use 50k for insertion
    benchmarkLinearVsBinary(sortSearchDataset);      // Use main realistic dataset
    benchmarkAllSorting(sortSearchDataset);          // Use main realistic dataset

    printf("\n[INFO] Benchmarks completed on multiple dataset sizes.\n");
}