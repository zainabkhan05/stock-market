#ifndef DATASTREAM_H
#define DATASTREAM_H

#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <chrono>
#include <thread>

using namespace std;

// ============================================
// DATA STREAM HEADER - DataStream.h
// Author: AMNA
// Purpose: Queue-based live stock updates
// Manages FIFO queue of real-time data
// ============================================

// Structure to store live stock updates (from data stream)
struct StockUpdate {
    string symbol;
    double price;
    long timestamp;
};

// Queue for live stock updates
extern queue<StockUpdate> stockQueue;

// Function to insert new stock update into the queue
void enqueueData(const StockUpdate& data);

// Function to remove the oldest stock update
StockUpdate dequeueData();

// Function to generate a random stock update (from data stream)
StockUpdate generateStockDataStream();

// Stream simulation - generates new data every 2 seconds
void startDataStream();

#endif
