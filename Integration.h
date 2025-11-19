#ifndef INTEGRATION_H
#define INTEGRATION_H

#include <vector>
#include "Display.h"
#include "HashMap.h"
#include "Heap.h"

// ============================================
// INTEGRATION HEADER - Integration.h
// Author: ZAINAB KHAN (CT-24123)
// Purpose: Combine all DSA modules
// 
// Integrates:
// - AMNA: Data Stream (Queue)
// - TEHZEEB: Hash Map (Fast Lookup)
// - AYESHA: Heap (Top Gainers/Losers)
// ============================================

// Get top gainers and losers using Ayesha's heap
void getTopMoversFromHeap(vector<Stock>& allStocks, 
                          vector<StockGainLoss>& topGainers, 
                          vector<StockGainLoss>& topLosers, 
                          int count = 3);

// Update display with integrated data from all sources
void renderIntegratedDashboard(sf::RenderWindow& window, 
                               StockMap& stockMap,
                               vector<StockGainLoss>& topGainers,
                               vector<StockGainLoss>& topLosers,
                               sf::Font& font);

#endif
