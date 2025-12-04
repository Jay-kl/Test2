#include "GroupManager.h"
#include "Stock.h"
#include <iostream>
#include <map>
#include <vector>
#include <string>

using namespace std;
using namespace fre;

int main() {
    cout << "========================================" << endl;
    cout << "    GroupManager Test Program" << endl;
    cout << "========================================\n" << endl;

    // Create a map of stocks with test data
    map<string, Stock> allStocks;

    // Technology Sector - 20 stocks
    for (int i = 0; i < 20; i++) {
        Stock stock;
        stock.setTicker("TECH" + to_string(i));
        stock.setSector("Technology");
        stock.setSurprisePct(10.0 - i * 1.0); // 10.0, 9.0, 8.0, ..., -9.0
        allStocks["TECH" + to_string(i)] = stock;
    }

    // Healthcare Sector - 15 stocks
    for (int i = 0; i < 15; i++) {
        Stock stock;
        stock.setTicker("HLTH" + to_string(i));
        stock.setSector("Healthcare");
        stock.setSurprisePct(8.0 - i * 1.0); // 8.0, 7.0, 6.0, ..., -6.0
        allStocks["HLTH" + to_string(i)] = stock;
    }

    // Financial Sector - 25 stocks
    for (int i = 0; i < 25; i++) {
        Stock stock;
        stock.setTicker("FIN" + to_string(i));
        stock.setSector("Financial");
        stock.setSurprisePct(15.0 - i * 1.2); // 15.0, 13.8, 12.6, ..., -13.8
        allStocks["FIN" + to_string(i)] = stock;
    }

    // Energy Sector - 18 stocks
    for (int i = 0; i < 18; i++) {
        Stock stock;
        stock.setTicker("ENRG" + to_string(i));
        stock.setSector("Energy");
        stock.setSurprisePct(12.0 - i * 1.3); // varying values
        allStocks["ENRG" + to_string(i)] = stock;
    }

    // Consumer Sector - 22 stocks
    for (int i = 0; i < 22; i++) {
        Stock stock;
        stock.setTicker("CONS" + to_string(i));
        stock.setSector("Consumer");
        stock.setSurprisePct(9.0 - i * 0.8);
        allStocks["CONS" + to_string(i)] = stock;
    }

    cout << "Total stocks created: " << allStocks.size() << "\n" << endl;

    // Initialize GroupManager
    cout << "Initializing GroupManager..." << endl;
    GroupManager groupMgr(allStocks);
    cout << endl;

    // Call partition()
    cout << "Calling partition()..." << endl;
    groupMgr.partition();
    cout << endl;

    // Display some stocks from each group
    vector<Stock*>& beatStocks = groupMgr.GetBeatStocks();
    vector<Stock*>& meetStocks = groupMgr.GetMeetStocks();
    vector<Stock*>& missStocks = groupMgr.GetMissStocks();

    cout << "\n--- Sample Beat Stocks (first 5) ---" << endl;
    for (size_t i = 0; i < min(size_t(5), beatStocks.size()); i++) {
        cout << "  " << beatStocks[i]->getTicker() 
             << " (" << beatStocks[i]->getSector() << ")"
             << " - SurprisePct: " << beatStocks[i]->getSurprisePct()
             << " - Group: " << beatStocks[i]->getGroup() << endl;
    }

    cout << "\n--- Sample Meet Stocks (first 5) ---" << endl;
    for (size_t i = 0; i < min(size_t(5), meetStocks.size()); i++) {
        cout << "  " << meetStocks[i]->getTicker() 
             << " (" << meetStocks[i]->getSector() << ")"
             << " - SurprisePct: " << meetStocks[i]->getSurprisePct()
             << " - Group: " << meetStocks[i]->getGroup() << endl;
    }

    cout << "\n--- Sample Miss Stocks (first 5) ---" << endl;
    for (size_t i = 0; i < min(size_t(5), missStocks.size()); i++) {
        cout << "  " << missStocks[i]->getTicker() 
             << " (" << missStocks[i]->getSector() << ")"
             << " - SurprisePct: " << missStocks[i]->getSurprisePct()
             << " - Group: " << missStocks[i]->getGroup() << endl;
    }

    // Test sampleStocks()
    cout << "\n========================================" << endl;
    cout << "Testing sampleStocks() with sample size = 10" << endl;
    cout << "========================================\n" << endl;

    vector<Stock*> beatSample, meetSample, missSample;
    groupMgr.sampleStocks(beatSample, meetSample, missSample, 10);

    cout << "\n--- Beat Sample (10 stocks) ---" << endl;
    for (size_t i = 0; i < beatSample.size(); i++) {
        cout << "  " << i + 1 << ". " << beatSample[i]->getTicker() 
             << " (" << beatSample[i]->getSector() << ")"
             << " - SurprisePct: " << beatSample[i]->getSurprisePct() << endl;
    }

    cout << "\n--- Meet Sample (10 stocks) ---" << endl;
    for (size_t i = 0; i < meetSample.size(); i++) {
        cout << "  " << i + 1 << ". " << meetSample[i]->getTicker() 
             << " (" << meetSample[i]->getSector() << ")"
             << " - SurprisePct: " << meetSample[i]->getSurprisePct() << endl;
    }

    cout << "\n--- Miss Sample (10 stocks) ---" << endl;
    for (size_t i = 0; i < missSample.size(); i++) {
        cout << "  " << i + 1 << ". " << missSample[i]->getTicker() 
             << " (" << missSample[i]->getSector() << ")"
             << " - SurprisePct: " << missSample[i]->getSurprisePct() << endl;
    }

    cout << "\n========================================" << endl;
    cout << "    Test Completed Successfully!" << endl;
    cout << "========================================" << endl;

    return 0;
}
