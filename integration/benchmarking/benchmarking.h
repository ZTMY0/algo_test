#ifndef BENCHMARKING_H
#define BENCHMARKING_H

#include "../../modules/1- arrays_linkedlist/storage.h"
#include "../../modules/4- searching/blacklist.h"
#include "../../modules/5- sorting/ranking.h"

// Benchmark functions
void benchmarkArraysVsLinkedList(const char* filename);
void benchmarkLinearVsBinary(const char* filename);
void benchmarkAllSorting(const char* filename);

// Optional: run all benchmarks
void runAllBenchmarks(const char* insertionDataset, const char* sortSearchDataset);

#endif