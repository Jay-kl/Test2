#pragma once
#include <map>
#include <string>
#include <vector>

using namespace std;
namespace fre {

    class Stock;  // Only use pointer to Stock -> forward declareation is enough

    class GroupManager {
    private:
        // Reference to allStocks constructed in Main.cpp
        map<string, Stock>& allStocks;

        vector<Stock*> beatStocks;
        vector<Stock*> meetStocks;
        vector<Stock*> missStocks;
    public:
        // Only use constructor with "allStocks"
        GroupManager(map<string, Stock>& allStocks_): allStocks(allStocks_) {}
         
        void partition();
        void sampleStocks(vector<Stock*>& beatSample, vector<Stock*>& meetSample, vector<Stock*>& missSample, int sampleSize = 30);

        vector<Stock*>& GetBeatStocks()  { return beatStocks; }
        vector<Stock*>& GetMeetStocks()  { return meetStocks; }
        vector<Stock*>& GetMissStocks()  { return missStocks; }
    };

}
