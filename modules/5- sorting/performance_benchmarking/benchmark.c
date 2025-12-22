#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../1- arrays_linkedlist/storage.h"
#include "../5- sorting/ranking.h"

void benchmarkSort(void (*sortFunc)(UserFail*, int), UserFail* arr, int n, const char* name, const char* complexity) {
    UserFail* tmp = malloc(n * sizeof(UserFail));
    memcpy(tmp, arr, n * sizeof(UserFail));
    clock_t start = clock();
    sortFunc(tmp, n);
    clock_t end = clock();
    printf("%s (%s): time = %f ms\n", name, complexity, (double)(end-start)/CLOCKS_PER_SEC*1000);
    free(tmp);
}

int main() {
    const char* filename = "login_100k.csv";
    LoginStorage storage;
    initStorage(&storage);
    loadCSV(&storage, filename);

    UserFail* users = malloc(storage.arraySize * sizeof(UserFail));
    int numUsers = 0;

    for (int i=0;i<storage.arraySize;i++){
        if(strcmp(storage.recordsArray[i].status,"FAIL")==0){
            int found=0;
            for(int j=0;j<numUsers;j++){
                if(strcmp(users[j].username,storage.recordsArray[i].username)==0){
                    users[j].failCount++;
                    found=1;
                    break;
                }
            }
            if(!found){
                strcpy(users[numUsers].username, storage.recordsArray[i].username);
                users[numUsers].failCount=1;
                numUsers++;
            }
        }
    }

    printf("Unique users with failed logins: %d\n", numUsers);

    benchmarkSort(bubbleSortWrapper, users, numUsers, "Bubble Sort", "O(n^2)");
    benchmarkSort(insertionSortWrapper, users, numUsers, "Insertion Sort", "O(n^2)");
    benchmarkSort(quickSortWrapper, users, numUsers, "Quick Sort", "O(n log n) avg, O(n^2) worst");
    benchmarkSort(mergeSortWrapper, users, numUsers, "Merge Sort", "O(n log n)");

    free(users);
    freeStorage(&storage);
    return 0;
}