#include "DataStream.h"

// ============================================
// DATA STREAM IMPLEMENTATION - DataStream.cpp
// Author: AMNA
// Purpose: Queue operations & data generation
// ============================================
// Simulates live stock updates via FIFO queue
// Used in main() via startDataStream() thread
// ============================================

// Queue for live stock updates
queue<StockUpdate> stockQueue;

// Function to insert new stock update into the queue
void enqueueData(const StockUpdate& data) {
    stockQueue.push(data);
    cout << "[ENQUEUE] Added: " 
         << data.symbol << " | $" << data.price 
         << " | time: " << data.timestamp << endl;
}

// Function to remove the oldest stock update
StockUpdate dequeueData() {
    if (stockQueue.empty()) {
        return {"NONE", 0.0, 0};
    }

    StockUpdate removed = stockQueue.front();
    stockQueue.pop();
    
    cout << "[DEQUEUE] Removed: " 
         << removed.symbol << " | $" << removed.price 
         << " | time: " << removed.timestamp << endl;

    return removed;
}

// Function to generate a random stock update (from data stream)
StockUpdate generateStockDataStream() {
    vector<string> symbols = {"AAPL", "TSLA", "MSFT", "GOOG", "AMZN"};

    StockUpdate s;
    s.symbol = symbols[rand() % symbols.size()];
    s.price = (rand() % 1400 + 100) + (rand() % 100) / 100.0;
    s.timestamp = time(nullptr);

    return s;
}

// Stream simulation - generates new data every 2 seconds
void startDataStream() {
    cout << "Starting live stock data stream...\n\n";
    
    while (true) {
        StockUpdate newData = generateStockDataStream();
        enqueueData(newData);

        // If queue gets large, simulate streaming by removing oldest
        if (stockQueue.size() > 10) {
            dequeueData();
        }

        // Wait 2 seconds for next update
        this_thread::sleep_for(chrono::seconds(2));
    }
}
