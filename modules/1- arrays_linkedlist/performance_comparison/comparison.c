// comparison.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../storage.h"

// ------------------- Benchmark Functions -------------------

// Benchmark insertion: array vs linked list using CSV data
void benchmarkInsertion(LoginStorage* storage) {
    printf("\n--- Insertion Benchmark ---\n");

    // Array storage
    LoginStorage arrayStorage;
    initStorage(&arrayStorage);

    // Linked list storage
    LoginStorage listStorage;
    initStorage(&listStorage);

    // Array insertion
    clock_t start = clock();
    for (int i = 0; i < storage->arraySize; i++) {
        if (arrayStorage.arraySize >= arrayStorage.capacity) {
            arrayStorage.capacity *= 2;
            LoginRecord* tmp = realloc(arrayStorage.recordsArray,
                                       arrayStorage.capacity * sizeof(LoginRecord));
            if (!tmp) {
                perror("Failed to expand arrayStorage");
                exit(EXIT_FAILURE);
            }
            arrayStorage.recordsArray = tmp;
        }
        arrayStorage.recordsArray[arrayStorage.arraySize++] = storage->recordsArray[i];
    }
    clock_t end = clock();
    double elapsedArray = (double)(end - start) / CLOCKS_PER_SEC;

    // Linked list insertion
    start = clock();
    for (int i = 0; i < storage->arraySize; i++) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        if (!newNode) {
            perror("Failed to allocate Node");
            exit(EXIT_FAILURE);
        }
        newNode->data = storage->recordsArray[i];
        newNode->next = listStorage.head;
        listStorage.head = newNode;
        listStorage.arraySize++;
    }
    end = clock();
    double elapsedList = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Array insertion:       %.6f seconds (amortized O(1))\n", elapsedArray);
    printf("Linked list insertion: %.6f seconds (O(1) per insertion)\n", elapsedList);

    freeStorage(&arrayStorage);
    freeStorage(&listStorage);
}

// Compare traversal of array and linked list
void benchmarkTraversal(LoginStorage* storage) {
    printf("\n--- Traversal Benchmark ---\n");

    // Create a linked list from the array data for fair comparison
    LoginStorage listStorage;
    initStorage(&listStorage);
    
    // Build the linked list
    for (int i = 0; i < storage->arraySize; i++) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        if (!newNode) {
            perror("Failed to allocate Node");
            exit(EXIT_FAILURE);
        }
        newNode->data = storage->recordsArray[i];
        newNode->next = listStorage.head;
        listStorage.head = newNode;
    }

    // Array traversal
    clock_t start = clock();
    for (int i = 0; i < storage->arraySize; i++) {
        volatile LoginRecord r = storage->recordsArray[i];
        (void)r; // Suppress unused warning
    }
    clock_t end = clock();
    double elapsedArray = (double)(end - start) / CLOCKS_PER_SEC;

    // Linked list traversal
    start = clock();
    Node* cur = listStorage.head;
    while (cur) {
        volatile LoginRecord r = cur->data;
        (void)r; // Suppress unused warning
        cur = cur->next;
    }
    end = clock();
    double elapsedList = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Array traversal:       %.6f seconds (O(n))\n", elapsedArray);
    printf("Linked list traversal: %.6f seconds (O(n))\n", elapsedList);
    
    freeStorage(&listStorage);
}

// Compare deletion of linked list
void benchmarkDeletion(LoginStorage* storage) {
    printf("\n--- Deletion Benchmark ---\n");

    // Create a separate linked list for deletion benchmark
    LoginStorage listStorage;
    initStorage(&listStorage);
    
    // Build the linked list
    for (int i = 0; i < storage->arraySize; i++) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        if (!newNode) {
            perror("Failed to allocate Node");
            exit(EXIT_FAILURE);
        }
        newNode->data = storage->recordsArray[i];
        newNode->next = listStorage.head;
        listStorage.head = newNode;
    }

    clock_t start = clock();
    Node* cur = listStorage.head;
    Node* tmp;
    while (cur) {
        tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    listStorage.head = NULL;
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Deleted all records from linked list in %.6f seconds (O(n))\n", elapsed);
}

// Demonstrate amortized O(1) insertion for dynamic arrays
void benchmarkAmortizedInsertion(const char* filename, const char* label) {
    printf("\n--- Amortized O(1) Demonstration: %s ---\n", label);

    LoginStorage src;
    initStorage(&src);
    loadCSV(&src, filename);
    
    if (src.arraySize == 0) {
        printf("Warning: No records loaded from %s, skipping benchmark.\n", filename);
        freeStorage(&src);
        return;
    }

    LoginStorage dst;
    initStorage(&dst);

    clock_t start = clock();
    for (int i = 0; i < src.arraySize; i++) {
        addRecord(&dst, src.recordsArray[i]);
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    double avgPerRecord = elapsed / src.arraySize;

    printf("Inserted %d records in %.6f seconds (avg %.9f s per record)\n",
           src.arraySize, elapsed, avgPerRecord);
    printf("Demonstrates amortized O(1) insertion for dynamic array.\n");

    freeStorage(&src);
    freeStorage(&dst);
}

// Run benchmarks on CSV data
void runCSVBenchmarks() {
    LoginStorage storage;
    initStorage(&storage);

    printf("Loading CSV dataset (large)...\n");
    loadCSV(&storage, "large_dataset.csv");
    
    if (storage.arraySize == 0) {
        printf("Error: No records loaded. Please ensure 'large_dataset.csv' exists.\n");
        freeStorage(&storage);
        return;
    }
    
    printf("Loaded %d records from CSV.\n", storage.arraySize);

    benchmarkInsertion(&storage);
    benchmarkTraversal(&storage);
    benchmarkDeletion(&storage);

    // Amortized O(1) demonstration
    benchmarkAmortizedInsertion("medium_dataset.csv", "Medium CSV (~10,000 records)");
    benchmarkAmortizedInsertion("large_dataset.csv", "Large CSV (~30,000 records)");

    freeStorage(&storage);
}

int main() {
    printf("=== LoginStorage Performance Comparison (CSV) ===\n");
    runCSVBenchmarks();
    return 0;
}