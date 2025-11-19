#ifndef HASHMAP_H
#define HASHMAP_H

#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

// ============================================
// HASH MAP HEADER - HashMap.h
// Author: TEHZEEB
// Purpose: Fast O(1) stock lookup & history
// Uses unordered_map for efficient access
// Stores price history (max 5 entries/stock)
// ============================================

struct StockRecord {
    string symbol;
    double currentPrice;
    double previousPrice;
    vector<double> history;
};

class StockMap {
private:
    unordered_map<string, StockRecord> stocks;
    const int HISTORY_LIMIT = 5;

public:
    void insertStock(string symbol, double price);
    void updateStock(string symbol, double price);
    unordered_map<string, StockRecord>& getAll();
    StockRecord* getStock(string symbol);
};

#endif
