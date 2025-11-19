#include "HashMap.h"

// ============================================
// HASH MAP IMPLEMENTATION - HashMap.cpp
// Author: TEHZEEB
// Purpose: Stock record management
// ============================================
// insertStock: Add new stock to map
// updateStock: Update price & maintain history
// getAll: Return all stocks
// getStock: O(1) lookup by symbol

void StockMap::insertStock(string symbol, double price) {
    stocks[symbol] = {symbol, price, price, {price}};
}

void StockMap::updateStock(string symbol, double price) {
    if (stocks.find(symbol) == stocks.end()) {
        insertStock(symbol, price);
        return;
    }
    
    auto &rec = stocks[symbol];
    rec.previousPrice = rec.currentPrice;
    rec.currentPrice = price;

    rec.history.push_back(price);
    if (rec.history.size() > HISTORY_LIMIT)
        rec.history.erase(rec.history.begin());
}

unordered_map<string, StockRecord>& StockMap::getAll() {
    return stocks;
}

StockRecord* StockMap::getStock(string symbol) {
    if (stocks.find(symbol) != stocks.end()) {
        return &stocks[symbol];
    }
    return nullptr;
}
