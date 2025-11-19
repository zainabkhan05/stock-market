#include "Integration.h"
#include <algorithm>

// ============================================
// INTEGRATION IMPLEMENTATION - Integration.cpp
// Author: ZAINAB KHAN 
// Purpose: Connect all DSA modules
// ============================================
//
// getTopMoversFromHeap:
//   - Converts Stock vector to StockGainLoss array
//   - Uses heap functions to find extremes
//   - Returns top k gainers and top k losers
//
// renderIntegratedDashboard:
//   - Renders main stock table (from hash map)
//   - Displays top gainers/losers (from heap)
//   - Shows price history (from hash map)
// ============================================

void getTopMoversFromHeap(vector<Stock>& allStocks, 
                          vector<StockGainLoss>& topGainers, 
                          vector<StockGainLoss>& topLosers, 
                          int count) {
    if (allStocks.empty()) return;
    
    // Create array for heap operations (convert from Stock to StockGainLoss)
    StockGainLoss* arr = new StockGainLoss[allStocks.size()];
    for (size_t i = 0; i < allStocks.size(); i++) {
        arr[i] = {allStocks[i].symbol, allStocks[i].change};
    }
    
    // Use Ayesha's heap to get top gainers and losers
    topGainers = getTopGainers(arr, allStocks.size(), count);
    topLosers = getTopLosers(arr, allStocks.size(), count);
    
    delete[] arr;
}

void renderIntegratedDashboard(sf::RenderWindow& window, 
                               StockMap& stockMap,
                               vector<StockGainLoss>& topGainers,
                               vector<StockGainLoss>& topLosers,
                               sf::Font& font) {
    window.clear(sf::Color::Black);
    
    // ========== HEADER SECTION ==========
    sf::RectangleShape headerBg({1200.f, 80.f});
    headerBg.setFillColor(sf::Color(20, 20, 50));
    headerBg.setPosition({0.f, 0.f});
    window.draw(headerBg);

    drawText(window, "INTEGRATED STOCK DASHBOARD", 400.f, 30.f, 28, sf::Color::Cyan, font);

    sf::RectangleShape titleBorder({1200.f, 5.f});
    titleBorder.setFillColor(sf::Color::Cyan);
    titleBorder.setPosition({0.f, 80.f});
    window.draw(titleBorder);

    // ========== RENDER MAIN STOCK TABLE FROM HASH MAP ==========
    int tableStartY = 100;
    sf::RectangleShape tableHeader({1200.f, 40.f});
    tableHeader.setFillColor(sf::Color(0, 120, 120));
    tableHeader.setPosition({0.f, (float)tableStartY});
    window.draw(tableHeader);

    drawText(window, "SYMBOL", 20.f, 110.f, 14, sf::Color::White, font);
    drawText(window, "PRICE", 150.f, 110.f, 14, sf::Color::White, font);
    drawText(window, "PREV PRICE", 280.f, 110.f, 14, sf::Color::White, font);

    int rowY = tableStartY + 40;
    int rowHeight = 40;
    
    auto& allStocks = stockMap.getAll();
    for (auto& pair : allStocks) {
        StockRecord& record = pair.second;
        
        sf::RectangleShape rowBg({1200.f, (float)rowHeight});
        rowBg.setFillColor(sf::Color(30, 30, 50));
        rowBg.setPosition({0.f, (float)rowY});
        window.draw(rowBg);

        drawText(window, record.symbol, 20.f, (float)(rowY + 10), 12, sf::Color::White, font);
        drawText(window, "$" + formatNumber(record.currentPrice), 150.f, (float)(rowY + 10), 12, sf::Color::Green, font);
        drawText(window, "$" + formatNumber(record.previousPrice), 280.f, (float)(rowY + 10), 12, sf::Color::Yellow, font);

        rowY += rowHeight;
    }

    // ========== SIDE PANEL FOR TOP MOVERS ==========
    sf::RectangleShape sidePanel({300.f, 600.f});
    sidePanel.setFillColor(sf::Color(15, 15, 40));
    sidePanel.setPosition({1220.f, 0.f});
    window.draw(sidePanel);

    sf::RectangleShape sidePanelBorder({3.f, 600.f});
    sidePanelBorder.setFillColor(sf::Color::Cyan);
    sidePanelBorder.setPosition({1220.f, 0.f});
    window.draw(sidePanelBorder);

    // ========== RENDER TOP GAINERS FROM HEAP ==========
    drawText(window, "TOP GAINERS", 1240.f, 20.f, 14, sf::Color::Green, font);
    
    int gainerY = 50;
    for (size_t i = 0; i < topGainers.size(); i++) {
        string gainText = topGainers[i].name + " (" + formatNumber(topGainers[i].change) + "%)";
        drawText(window, gainText, 1240.f, (float)gainerY, 11, sf::Color::Green, font);
        gainerY += 25;
    }

    // ========== RENDER TOP LOSERS FROM HEAP ==========
    drawText(window, "TOP LOSERS", 1240.f, 180.f, 14, sf::Color::Red, font);
    
    int loserY = 210;
    for (size_t i = 0; i < topLosers.size(); i++) {
        string loseText = topLosers[i].name + " (" + formatNumber(topLosers[i].change) + "%)";
        drawText(window, loseText, 1240.f, (float)loserY, 11, sf::Color::Red, font);
        loserY += 25;
    }

    // ========== RENDER PRICE HISTORY FROM HASH MAP ==========
    drawText(window, "PRICE HISTORY", 1240.f, 340.f, 14, sf::Color::Cyan, font);

    int historyY = 370;
    const float chartX = 1240.f;
    const float chartW = 260.f;
    const float chartH = 40.f;
    for (auto& pair : allStocks) {
        StockRecord& record = pair.second;
        if (!record.history.empty()) {
            // Draw symbol label
            drawText(window, record.symbol, chartX, (float)historyY, 12, sf::Color::White, font);

            // Draw sparkline chart for history
            // history vector is recent prices (oldest -> newest)
            drawSparkline(window, record.history, chartX + 10.f, (float)(historyY + 12), chartW, chartH, sf::Color::Yellow);

            historyY += (int)(chartH + 20.f);
            if (historyY > 550) break;
        }
    }
    
    window.display();
}
