#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include "DataStream.h"
#include "Display.h"
#include "StockAPI.h"

using namespace std;

// ============================================
// MAIN PROGRAM - gui.cpp
// Author: ZAINAB KHAN 
// 
// Integrates all components:
// - AMNA: Data Stream (Queue operations)
// - ZAINAB: API Integration (Finnhub API)
// - ZAINAB: Display Logic (SFML rendering)
// - TEHZEEB: Hash Map (fast lookup)
// - AYESHA: Heap (top gainers/losers)
// 
// Uses Finnhub API for REAL market data!
// ============================================

// Convert API data to Display format
Stock convertAPIDataToStock(const RealTimeStockData& apiData) {
    return {
        apiData.symbol,
        apiData.currentPrice,
        apiData.change,
        apiData.open,
        apiData.high,
        apiData.low
    };
}

int main() {
    srand(time(0));

    // Load Arial font from Windows
    sf::Font font;
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        cerr << "Error loading font" << endl;
        return -1;
    }

    // Initialize Finnhub API with your key
    StockAPI api("d4c9sohr01qudf6haun0d4c9sohr01qudf6haung");
    
    // Stocks to monitor
    vector<string> watchlist = {"AAPL", "GOOG", "AMZN", "TSLA", "MSFT"};
    
    sf::RenderWindow window(sf::VideoMode({1520u, 600u}), "Stock Monitoring System - REAL DATA (Finnhub API)");
    window.setFramerateLimit(60); // Render at 60 FPS
    
    // Start data stream in a separate thread (Amna's CODE)
    thread dataThread(startDataStream);
    dataThread.detach();
    
    auto lastUpdate = std::chrono::steady_clock::now();
    vector<Stock> data = generateData(); // Initialize with default data to display immediately
    
    cout << "\n=== FETCHING REAL STOCK DATA FROM FINNHUB API ===" << endl;

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Update data every 5 seconds (API rate limiting)
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastUpdate).count();
        
        if (elapsed >= 5000) {
            cout << "\n--- Fetching real-time data ---" << endl;
            
            // Fetch REAL data from Finnhub API
            vector<RealTimeStockData> apiData = api.fetchMultipleStocks(watchlist);
            
            // Convert to display format
            data.clear();
            for (const auto& stock : apiData) {
                data.push_back(convertAPIDataToStock(stock));
            }
            
            cout << "Updated " << data.size() << " stocks from Finnhub API" << endl;
            lastUpdate = now;
        }

        // Always render the window
        drawDashboard(window, data, font);
    }

    return 0;
}
