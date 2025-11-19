#include "StockAPI.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <fstream>

using namespace std;

// ============================================
// STOCK API IMPLEMENTATION - StockAPI.cpp
// Author: ZAINAB KHAN (CT-24123)
// Purpose: Fetch & parse JSON from Finnhub
// ============================================

// Simple JSON value extractor
double extractJsonValue(const string& json, const string& key) {
    try {
        size_t pos = json.find("\"" + key + "\"");
        if (pos == string::npos) return 0.0;
        
        pos = json.find(":", pos);
        if (pos == string::npos) return 0.0;
        
        string value;
        size_t start = pos + 1;
        size_t end = json.find_first_of(",}", start);
        
        if (end != string::npos) {
            value = json.substr(start, end - start);
        } else {
            value = json.substr(start);
        }
        
        // Remove whitespace
        value.erase(0, value.find_first_not_of(" \t\n\r"));
        value.erase(value.find_last_not_of(" \t\n\r") + 1);
        
        return stod(value);
    } catch (...) {
        return 0.0;
    }
}

StockAPI::StockAPI(string key) {
    apiKey = key;
    baseURL = "https://finnhub.io/api/v1/quote?symbol=";
}

RealTimeStockData StockAPI::fetchStockData(string symbol) {
    RealTimeStockData data;
    data.symbol = symbol;
    data.timestamp = time(nullptr);
    
    // Build the curl command
    string url = baseURL + symbol + "&token=" + apiKey;
    string curlCmd = "curl -s \"" + url + "\" > temp_stock_data.json";
    
    // Execute curl command
    int result = system(curlCmd.c_str());
    if (result != 0) {
        cerr << "Failed to fetch data for " << symbol << endl;
        return data;
    }
    
    // Read the response from temp file
    ifstream file("temp_stock_data.json");
    string response((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    
    // Delete temp file
    system("del temp_stock_data.json 2>nul");
    
    // Parse JSON response
    try {
        data.currentPrice = extractJsonValue(response, "c");
        data.open = extractJsonValue(response, "o");
        data.high = extractJsonValue(response, "h");
        data.low = extractJsonValue(response, "l");
        data.previousClose = extractJsonValue(response, "pc");
        
        // Calculate percentage change
        if (data.previousClose > 0) {
            data.change = ((data.currentPrice - data.previousClose) / data.previousClose) * 100;
        }
        
        cout << "[API] Fetched: " << symbol << " | Price: $" << fixed << setprecision(2) << data.currentPrice 
             << " | Prev Close: $" << data.previousClose << " | Change: " << setprecision(6) << data.change << "%" << endl;
    } catch (exception& e) {
        cerr << "Exception parsing response: " << e.what() << endl;
    }
    
    return data;
}

vector<RealTimeStockData> StockAPI::fetchMultipleStocks(vector<string> symbols) {
    vector<RealTimeStockData> results;
    for (const auto& symbol : symbols) {
        results.push_back(fetchStockData(symbol));
    }
    return results;
}
