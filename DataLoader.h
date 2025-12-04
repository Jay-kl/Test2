/*
Edit history:

11-20-2025: 
    Iris Liu: Created functions ReadEarningsCSV, AddSectorInfo, and CreateStocksMap
11-21-2025:
    Charon Tang: Created function AddAdjPrice
                 Put everything under namespace fre
11-22-2025:
    Iris Liu: Added a test function TestMap

*/


// Loads data from earnings and sector CSVs to building a map of Stocks with stock ticker (symbol) as the key.
#pragma once
#include <map>
#include <string>
#include "CurlLoader.h"
#include "Stock.h"

using namespace std;
namespace fre {
    void ReadEarningsCSV(map<string, Stock>& allStocks, const string& filename);
    void AddSectorInfo(map<string, Stock>& allStocks, const string& filename);
    void AddAdjPrice(map<string, Stock>& stockMap, int N, bool showProgress = false);
    map<string, Stock> CreateStocksMap(const string& earningsFile, const string& sectorFile);
    map<string, Stock> TestMap();
}