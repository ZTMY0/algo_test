#include <stdio.h>
#include "benchmarking.h"

int main() {
    const char* mediumFile = "../../datasets/realistic_login_dataset.csv";
    const char* sortSearchDataset = "medium_dataset.csv";

    printf("=== Running Benchmark Suite ===\n");

    // Call the benchmark function
    runAllBenchmarks(mediumFile, sortSearchDataset);

    printf("\n=== Benchmark Suite Completed ===\n");
    return 0;
}