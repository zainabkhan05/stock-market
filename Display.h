#ifndef DISPLAY_H
#define DISPLAY_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

using namespace std;

// ============================================
// DISPLAY HEADER - Display.h
// Author: ZAINAB KHAN (CT-24123)
// Purpose: SFML GUI rendering components
// ============================================

// Structure to store stock information (for display)
struct Stock {
    string symbol;
    double price;
    double change;
    double openPrice;
    double highPrice;
    double lowPrice;
};

// Format number to 2 decimal places
string formatNumber(double num);

// Determine gainer/loser status
string getCategory(double change);

// Generate default stock data for display
vector<Stock> generateData();

// Draw text on the window
void drawText(sf::RenderWindow& window, const string& text, float x, float y, 
              unsigned int size, sf::Color color, sf::Font& font);

// Draw a small sparkline (mini line chart) for a sequence of recent prices
void drawSparkline(sf::RenderWindow& window, const vector<double>& history,
                   float x, float y, float w, float h, sf::Color color);

// Draw the main dashboard
void drawDashboard(sf::RenderWindow& window, vector<Stock> stocks, sf::Font& font);

#endif
