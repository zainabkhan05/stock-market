#include "Heap.h"

// ============================================
// HEAP IMPLEMENTATION - Heap.cpp
// Author: AYESHA
// Purpose: Heap sort & extract top movers
// ============================================
// heapifyMax: Maintain max heap property
// buildMaxHeap: Build max heap from array
// heapifyMin: Maintain min heap property
// buildMinHeap: Build min heap from array
// getTopGainers: Extract k best performers
// getTopLosers: Extract k worst performers

// MAX HEAP for Gainers
void heapifyMax(StockGainLoss arr[], int n, int i) {
    int largest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;
    if (left < n && arr[left].change > arr[largest].change)
        largest = left;
    if (right < n && arr[right].change > arr[largest].change)
        largest = right;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapifyMax(arr, n, largest);
    }
}

void buildMaxHeap(StockGainLoss arr[], int n) {
    for (int i = n/2 - 1; i >= 0; i--)
        heapifyMax(arr, n, i);
}

// MIN HEAP for Losers
void heapifyMin(StockGainLoss arr[], int n, int i) {
    int smallest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;
    if (left < n && arr[left].change < arr[smallest].change)
        smallest = left;
    if (right < n && arr[right].change < arr[smallest].change)
        smallest = right;
    if (smallest != i) {
        swap(arr[i], arr[smallest]);
        heapifyMin(arr, n, smallest);
    }
}

void buildMinHeap(StockGainLoss arr[], int n) {
    for (int i = n/2 - 1; i >= 0; i--)
        heapifyMin(arr, n, i);
}

// GET TOP GAINERS (MAX HEAP)
vector<StockGainLoss> getTopGainers(StockGainLoss arr[], int n, int k) {
    vector<StockGainLoss> gainers;
    StockGainLoss* tempArr = new StockGainLoss[n];
    for (int i = 0; i < n; i++) tempArr[i] = arr[i];
    
    buildMaxHeap(tempArr, n);
    for (int i = 0; i < k && i < n; i++) {
        gainers.push_back(tempArr[0]);
        swap(tempArr[0], tempArr[n-1-i]);
        heapifyMax(tempArr, n-1-i, 0);
    }
    
    delete[] tempArr;
    return gainers;
}

// GET TOP LOSERS (MIN HEAP)
vector<StockGainLoss> getTopLosers(StockGainLoss arr[], int n, int k) {
    vector<StockGainLoss> losers;
    StockGainLoss* tempArr = new StockGainLoss[n];
    for (int i = 0; i < n; i++) tempArr[i] = arr[i];
    
    buildMinHeap(tempArr, n);
    for (int i = 0; i < k && i < n; i++) {
        losers.push_back(tempArr[0]);
        swap(tempArr[0], tempArr[n-1-i]);
        heapifyMin(tempArr, n-1-i, 0);
    }
    
    delete[] tempArr;
    return losers;
}
