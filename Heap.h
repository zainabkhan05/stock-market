#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <vector>
#include "Display.h"
using namespace std;

// ============================================
// HEAP HEADER - Heap.h
// Author: AYESHA
// Purpose: Identify top gainers & losers
// ============================================
// MAX HEAP: Extract stocks with highest gains
// MIN HEAP: Extract stocks with biggest losses

// Helper struct for heap operations (uses Stock's change field)
struct StockGainLoss {
    string name;
    double change;   // % change (positive or negative)
};

// MAX HEAP for Gainers
void heapifyMax(StockGainLoss arr[], int n, int i);
void buildMaxHeap(StockGainLoss arr[], int n);

// MIN HEAP for Losers
void heapifyMin(StockGainLoss arr[], int n, int i);
void buildMinHeap(StockGainLoss arr[], int n);

// GET TOP GAINERS (MAX HEAP)
vector<StockGainLoss> getTopGainers(StockGainLoss arr[], int n, int k);

// GET TOP LOSERS (MIN HEAP)
vector<StockGainLoss> getTopLosers(StockGainLoss arr[], int n, int k);

#endif
