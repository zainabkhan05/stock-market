#ifndef STOCKAPI_H
#define STOCKAPI_H

#include <string>
#include <vector>

using namespace std;

// ============================================
// STOCK API HEADER - StockAPI.h
// Author: ZAINAB KHAN (CT-24123)
// Purpose: Real-time market data integration
// Uses Finnhub API for live stock quotes
// ============================================

struct RealTimeStockData {
    string symbol;
    double currentPrice;
    double previousClose;
    double change;
    double open;
    double high;
    double low;
    long timestamp;
};

class StockAPI {
private:
    string apiKey;
    string baseURL;
    
public:
    StockAPI(string key);
    RealTimeStockData fetchStockData(string symbol);
    vector<RealTimeStockData> fetchMultipleStocks(vector<string> symbols);
};

#endif
