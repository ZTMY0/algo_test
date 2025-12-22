#include "storage.h"

// the insertion was done using dynamic arrays because in our case it is the most efficient way of insertion, it will be explained better in the report, it's called an amortized O(1) (check report for detailed explanation)



// Helper Function : Convert string to uppercase
static void toUpper(char* str) {
    for (int i = 0; str[i]; i++)
        str[i] = toupper((unsigned char)str[i]);
}

// Core Functions 

void initStorage(LoginStorage* storage) {
    storage->arraySize = 0;
    storage->capacity = 10000;  // initial capacity, chosen so big to avoid realloc
    storage->recordsArray = malloc(storage->capacity * sizeof(LoginRecord)); // dynamic array allocation
    if (!storage->recordsArray) {
        perror("Failed to allocate recordsArray");
        exit(EXIT_FAILURE);
    }
    storage->head = NULL; // will serve for benchmarking
}

void freeStorage(LoginStorage* storage) {
    //free linked list (serves for benchmarking)
    Node* cur = storage->head;
    while (cur) {
        Node* tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    // Free dynamic array
    free(storage->recordsArray);
    storage->recordsArray = NULL;
    storage->arraySize = 0;
    storage->capacity = 0;
}


void addRecord(LoginStorage* storage, LoginRecord r) {
    // Expand dynamic array if needed
    if (storage->arraySize >= storage->capacity) {
        storage->capacity *= 2; // we multiply the initial capacity by 2 to make sure we have enough space for the record we want to add
        LoginRecord* tmp = realloc(storage->recordsArray, storage->capacity * sizeof(LoginRecord)); //reallocs the initial memory allocation, 
        if (!tmp) {
            perror("Failed to expand recordsArray");
            exit(EXIT_FAILURE);
        }
        storage->recordsArray = tmp;
    }
    storage->recordsArray[storage->arraySize++] = r; //simply appends the array if there's enough capacity (which is our case since we have a fixed size csv)

}

void loadCSV(LoginStorage* storage, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open CSV file '%s'\n", filename);
        return;
    }

    char line[512];

    // Skip header
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) < 5) continue;

        LoginRecord r;
        int fields = sscanf(line, "%19[^,],%19[^,],%9[^,],%15[^,],%49[^,],%49[^\n]", //this just serves for parsing, it just precises the length of the string and tell it to stop in at the comma
                            r.timestamp, r.username, r.status, //%19[^,] → read up to 19 chars or stop at comma
                            r.ip, r.location, r.device);
        if (fields != 6) continue;
        addRecord(storage, r); //dynamically adds the record to the array
    }

    fclose(file);
}


//  Filters 

void printRecordsByUsername(LoginStorage* storage, const char* username) {
    int found = 0;
    for (int i = 0; i < storage->arraySize; i++) {
        if (strcmp(storage->recordsArray[i].username, username) == 0) /* Checks if the input username matches the one in the position i */{ 
            LoginRecord* r = &storage->recordsArray[i];
            printf("%s | %s | %s | %s | %s | %s\n",
                   r->timestamp, r->username, r->status,
                   r->ip, r->location, r->device);
            found = 1;
        }
    }
    if (!found) {
        printf("No records found for username: '%s'\n", username);
    }
}

void printRecordsByStatus(LoginStorage* storage, const char* status) {
    char statusUpper[20];
    strncpy(statusUpper, status, 19); //copies the input to an array 
    statusUpper[19] = '\0';
    toUpper(statusUpper); // makes sure the input is in upper case to match the csv form

    int found = 0;
    for (int i = 0; i < storage->arraySize; i++) {
        if (strcmp(storage->recordsArray[i].status, statusUpper) == 0) /* Checks if the input status matches the one in the position i */ {
            LoginRecord* r = &storage->recordsArray[i];
            printf("%s | %s | %s | %s | %s | %s\n",
                   r->timestamp, r->username, r->status,
                   r->ip, r->location, r->device);
            found = 1;
        }
    }
    if (!found) {
        printf("No records found with status: '%s'\n", status);
    }
}

void printRecordsByIP(LoginStorage* storage, const char* ip) {
    int found = 0;
    for (int i = 0; i < storage->arraySize; i++) {
        if (strcmp(storage->recordsArray[i].ip, ip) == 0) /* Checks if the input ip address matches the one in the position i */{
            LoginRecord* r = &storage->recordsArray[i];
            printf("%s | %s | %s | %s | %s | %s\n",
                   r->timestamp, r->username, r->status,
                   r->ip, r->location, r->device);
            found = 1;
        }
    }
    if (!found) {
        printf("No records found for IP: '%s'\n", ip);
    }
}

// Summary 

void printSummary(LoginStorage* storage) {
    int success = 0, fail = 0;

    for (int i = 0; i < storage->arraySize; i++) {
        if (strcmp(storage->recordsArray[i].status, "SUCCESS") == 0) success++;
        else if (strcmp(storage->recordsArray[i].status, "FAIL") == 0) fail++;
    }

    printf("Total Records: %d\n", storage->arraySize);
    printf("Successful Logins: %d\n", success);
    printf("Failed Logins: %d\n", fail);
}