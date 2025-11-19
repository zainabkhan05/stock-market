#include "Display.h"
#include <ctime>
#include <cstdlib>
#include <iostream>
#include <cmath>

// ============================================
// DISPLAY IMPLEMENTATION - Display.cpp
// Author: ZAINAB KHAN 
// Purpose: Dashboard rendering & table layout
// ============================================

// Format number to 2 decimal places
string formatNumber(double num) {
    ostringstream out;
    out << fixed << setprecision(2) << num;
    return out.str();
}

// Determine gainer/loser status
string getCategory(double change) {
    if (change > 0) return "GAINER";
    if (change < 0) return "LOSER";
    return "NEUTRAL";
}

// Generate default stock data for display
vector<Stock> generateData() {
    vector<Stock> s = {
        {"AAPL", 190.0, 0.0, 185.0, 192.0, 184.0},
        {"GOOG", 140.0, 0.0, 138.0, 143.0, 137.0},
        {"AMZN", 175.0, 0.0, 172.0, 178.0, 171.0},
        {"TSLA", 240.0, 0.0, 235.0, 245.0, 233.0},
        {"MSFT", 420.0, 0.0, 415.0, 425.0, 413.0}
    };

    for (auto &st : s) {
        st.change = ((rand() % 400) - 200) / 100.0; // -2% to +2%
        st.price += st.price * (st.change / 100);
    }
    return s;
}

// Draw text on the window
void drawText(sf::RenderWindow& window, const string& text, float x, float y, 
              unsigned int size, sf::Color color, sf::Font& font) {
    sf::Text sfText(font);
    sfText.setString(text);
    sfText.setCharacterSize(size);
    sfText.setFillColor(color);
    sfText.setPosition({x, y});
    window.draw(sfText);
}

// Draw a small sparkline (mini line chart) for a sequence of recent prices
void drawSparkline(sf::RenderWindow& window, const vector<double>& history,
                   float x, float y, float w, float h, sf::Color color) {
    if (history.empty()) return;

    // Find min and max
    double minV = history[0], maxV = history[0];
    for (double v : history) {
        if (v < minV) minV = v;
        if (v > maxV) maxV = v;
    }
    // Avoid division by zero
    double range = maxV - minV;
    if (range == 0) range = fabs(minV) > 0 ? fabs(minV) : 1.0;

    size_t n = history.size();
    if (n < 2) {
        // Draw a single point
        float px = x + w / 2.f;
        float py = y + h / 2.f;
        sf::CircleShape dot(2.f);
        dot.setFillColor(color);
        dot.setPosition(px - 2.f, py - 2.f);
        window.draw(dot);
        return;
    }

    sf::VertexArray lines(sf::LinesStrip, (sf::Uint32)n);
    for (size_t i = 0; i < n; ++i) {
        double v = history[i];
        float fx = x + (float)i * (w / (float)(n - 1));
        float fy = y + h - (float)((v - minV) / range * h);
        lines[(sf::Uint32)i].position = {fx, fy};
        lines[(sf::Uint32)i].color = color;
    }

    // Background box
    sf::RectangleShape bg({w, h});
    bg.setFillColor(sf::Color(20, 20, 30));
    bg.setPosition({x, y});
    window.draw(bg);

    // Draw the line
    window.draw(lines);

    // Draw border
    sf::RectangleShape border({w, h});
    border.setPosition({x, y});
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineColor(sf::Color(80, 80, 90));
    border.setOutlineThickness(1.f);
    window.draw(border);
}

// Draw the main dashboard
void drawDashboard(sf::RenderWindow& window, vector<Stock> stocks, sf::Font& font) {
    window.clear(sf::Color::Black);
    
    // ========== HEADER SECTION ==========
    sf::RectangleShape headerBg({1200.f, 80.f});
    headerBg.setFillColor(sf::Color(20, 20, 50));
    headerBg.setPosition({0.f, 0.f});
    window.draw(headerBg);

    // Title
    drawText(window, "REAL-TIME STOCK MONITOR", 450.f, 30.f, 28, sf::Color::Cyan, font);

    // Title with border
    sf::RectangleShape titleBorder({1200.f, 5.f});
    titleBorder.setFillColor(sf::Color::Cyan);
    titleBorder.setPosition({0.f, 80.f});
    window.draw(titleBorder);

    // ========== SUMMARY STATS SECTION ==========
    int statsY = 100;
    sf::RectangleShape statBox({280.f, 70.f});
    
    // Portfolio Value Box
    statBox.setFillColor(sf::Color(40, 40, 80));
    statBox.setPosition({20.f, (float)statsY});
    window.draw(statBox);
    
    // Open Price Box
    statBox.setPosition({310.f, (float)statsY});
    window.draw(statBox);
    
    // High/Low Box
    statBox.setPosition({600.f, (float)statsY});
    window.draw(statBox);
    
    // Volume Box
    statBox.setPosition({890.f, (float)statsY});
    window.draw(statBox);

    // ========== TABLE HEADER ==========
    int tableStartY = 200;
    sf::RectangleShape tableHeader({1200.f, 40.f});
    tableHeader.setFillColor(sf::Color(0, 120, 120));
    tableHeader.setPosition({0.f, (float)tableStartY});
    window.draw(tableHeader);

    // Header text
    drawText(window, "SYMBOL", 20.f, 210.f, 14, sf::Color::White, font);
    drawText(window, "PRICE", 150.f, 210.f, 14, sf::Color::White, font);
    drawText(window, "CHANGE %", 280.f, 210.f, 14, sf::Color::White, font);
    drawText(window, "OPEN", 420.f, 210.f, 14, sf::Color::White, font);
    drawText(window, "HIGH", 540.f, 210.f, 14, sf::Color::White, font);
    drawText(window, "LOW", 660.f, 210.f, 14, sf::Color::White, font);
    drawText(window, "STATUS", 780.f, 210.f, 14, sf::Color::White, font);

    // ========== STOCK ROWS ==========
    int rowY = tableStartY + 40;
    int rowHeight = 50;
    
    for (size_t i = 0; i < stocks.size(); i++) {
        sf::RectangleShape rowBg({1200.f, (float)rowHeight});
        
        // Alternating row colors
        if (i % 2 == 0) {
            rowBg.setFillColor(sf::Color(30, 30, 50));
        } else {
            rowBg.setFillColor(sf::Color(20, 20, 40));
        }
        
        rowBg.setPosition({0.f, (float)rowY});
        window.draw(rowBg);

        // Highlight positive/negative changes
        if (stocks[i].change > 0) {
            sf::RectangleShape changeIndicator({15.f, (float)rowHeight});
            changeIndicator.setFillColor(sf::Color::Green);
            changeIndicator.setPosition({0.f, (float)rowY});
            window.draw(changeIndicator);
        } else if (stocks[i].change < 0) {
            sf::RectangleShape changeIndicator({15.f, (float)rowHeight});
            changeIndicator.setFillColor(sf::Color::Red);
            changeIndicator.setPosition({0.f, (float)rowY});
            window.draw(changeIndicator);
        }

        // Draw stock data
        sf::Color textColor = stocks[i].change >= 0 ? sf::Color::Green : sf::Color::Red;
        string category = getCategory(stocks[i].change);
        sf::Color categoryColor = stocks[i].change > 0 ? sf::Color::Green : (stocks[i].change < 0 ? sf::Color::Red : sf::Color::Yellow);
        drawText(window, stocks[i].symbol, 20.f, (float)(rowY + 15), 14, sf::Color::White, font);
        drawText(window, "$" + formatNumber(stocks[i].price), 150.f, (float)(rowY + 15), 14, textColor, font);
        
        // Format change with 4 decimal places to show small fluctuations
        ostringstream changeStr;
        changeStr << fixed << setprecision(4) << stocks[i].change << "%";
        drawText(window, changeStr.str(), 280.f, (float)(rowY + 15), 14, textColor, font);
        
        // DEBUG: Print to console
        cout << "Displaying: " << stocks[i].symbol << " - Change: " << changeStr.str() << endl;
        drawText(window, "$" + formatNumber(stocks[i].openPrice), 420.f, (float)(rowY + 15), 14, sf::Color::White, font);
        drawText(window, "$" + formatNumber(stocks[i].highPrice), 540.f, (float)(rowY + 15), 14, sf::Color::White, font);
        drawText(window, "$" + formatNumber(stocks[i].lowPrice), 660.f, (float)(rowY + 15), 14, sf::Color::White, font);
        drawText(window, category, 780.f, (float)(rowY + 15), 14, categoryColor, font);

        rowY += rowHeight;
    }

    // ========== FOOTER SECTION ==========
    int footerY = rowY + 20;
    sf::RectangleShape footerBg({1200.f, 60.f});
    footerBg.setFillColor(sf::Color(20, 20, 50));
    footerBg.setPosition({0.f, (float)footerY});
    window.draw(footerBg);

    sf::RectangleShape footerBorder({1200.f, 3.f});
    footerBorder.setFillColor(sf::Color::Cyan);
    footerBorder.setPosition({0.f, (float)footerY});
    window.draw(footerBorder);

    // ========== SIDE PANEL (Right side) ==========
    sf::RectangleShape sidePanel({300.f, 600.f});
    sidePanel.setFillColor(sf::Color(15, 15, 40));
    sidePanel.setPosition({1220.f, 0.f});
    window.draw(sidePanel);

    sf::RectangleShape sidePanelBorder({3.f, 600.f});
    sidePanelBorder.setFillColor(sf::Color::Cyan);
    sidePanelBorder.setPosition({1220.f, 0.f});
    window.draw(sidePanelBorder);

    window.display();
}
