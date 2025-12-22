#ifndef LOGIN_STORAGE_H
#define LOGIN_STORAGE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Structs 

typedef struct {
    char timestamp[20];
    char username[20];
    char status[10];
    char ip[16];
    char location[50];
    char device[50];
} LoginRecord;

typedef struct Node {
    LoginRecord data;
    struct Node* next;
} Node;

typedef struct {
    LoginRecord* recordsArray;  // dynamic array
    int arraySize;              // current number of records
    int capacity;               // total allocated slots
    Node* head;
} LoginStorage;

// Function Declarations 

void initStorage(LoginStorage* storage);
void freeStorage(LoginStorage* storage);  // free dynamic memory
void addRecord(LoginStorage* storage, LoginRecord r);
void loadCSV(LoginStorage* storage, const char* filename);

void printRecordsByUsername(LoginStorage* storage, const char* username);
void printRecordsByStatus(LoginStorage* storage, const char* status);
void printRecordsByIP(LoginStorage* storage, const char* ip);
void printSummary(LoginStorage* storage);

#endif