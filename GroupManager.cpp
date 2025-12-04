#include "GroupManager.h"
#include "Stock.h"
#include <algorithm>
#include <map>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>

using namespace std;

namespace fre {

    void GroupManager::partition() {
        // Clear previous results
        beatStocks.clear();
        meetStocks.clear();
        missStocks.clear();

        // Step1 (Sort): Classify stocks by sector, then sort each sector by SurprisePct descending
        map<string, vector<Stock*>> sectorMap;
        
        // Group stocks by sector
        for (auto& pair : allStocks) {
            Stock* stock = &pair.second;
            string sector = stock->getSector();
            sectorMap[sector].push_back(stock);
        }

        // Sort each sector by SurprisePct in descending order
        for (auto& sectorPair : sectorMap) {
            vector<Stock*>& stocks = sectorPair.second;
            sort(stocks.begin(), stocks.end(), 
                [](Stock* a, Stock* b) {
                    return a->getSurprisePct() > b->getSurprisePct();
                });
        }

        // Step2 (Cut): Calculate the total number of stocks in each sector and remove the top and bottom 2%
        // Step3 (Split): Divide the remaining stocks into three groups: Beat, Meet, Miss
        for (auto& sectorPair : sectorMap) {
            string sector = sectorPair.first;
            vector<Stock*>& stocks = sectorPair.second;
            int totalCount = stocks.size();

            if (totalCount == 0) continue;

            // Calculate how many to remove from each end (2%)
            int removeCount = static_cast<int>(ceil(totalCount * 0.02));
            
            // Calculate valid range
            int startIdx = removeCount;
            int endIdx = totalCount - removeCount;
            int validCount = endIdx - startIdx;

            if (validCount <= 0) {
                // If sector too small, skip trimming
                startIdx = 0;
                endIdx = totalCount;
                validCount = totalCount;
            }

            // Mark outliers (top 2% and bottom 2% that are excluded)
            for (int i = 0; i < startIdx; i++) {
                stocks[i]->setGroup("Outlier - Top 2%");
            }
            for (int i = endIdx; i < totalCount; i++) {
                stocks[i]->setGroup("Outlier - Bottom 2%");
            }

            // Split the remaining stocks into three groups
            // Beat: top 1/3, Meet: middle 1/3, Miss: bottom 1/3
            int groupSize = validCount / 3;
            int beatEnd = startIdx + groupSize;
            int meetEnd = beatEnd + groupSize;

            // Assign to Beat group (highest SurprisePct after removing outliers)
            for (int i = startIdx; i < beatEnd && i < endIdx; i++) {
                stocks[i]->setGroup("Beat");
                beatStocks.push_back(stocks[i]);
            }

            // Assign to Meet group (middle SurprisePct)
            for (int i = beatEnd; i < meetEnd && i < endIdx; i++) {
                stocks[i]->setGroup("Meet");
                meetStocks.push_back(stocks[i]);
            }

            // Assign to Miss group (lowest SurprisePct)
            for (int i = meetEnd; i < endIdx; i++) {
                stocks[i]->setGroup("Miss");
                missStocks.push_back(stocks[i]);
            }
        }

        cout << "Partition complete:" << endl;
        cout << "  Beat group: " << beatStocks.size() << " stocks" << endl;
        cout << "  Meet group: " << meetStocks.size() << " stocks" << endl;
        cout << "  Miss group: " << missStocks.size() << " stocks" << endl;
    }
    void GroupManager::sampleStocks(vector<Stock*>& beatSample, 
                                    vector<Stock*>& meetSample, 
                                    vector<Stock*>& missSample, 
                                    int sampleSize) {
        // Clear output vectors
        beatSample.clear();
        meetSample.clear();
        missSample.clear();

        static std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));

        // Sample from Beat group
        if (beatStocks.size() >= sampleSize) {
            vector<Stock*> tempBeat = beatStocks;
            std::shuffle(tempBeat.begin(), tempBeat.end(), rng);
            beatSample.assign(tempBeat.begin(), tempBeat.begin() + sampleSize);
        } else {
            cout << "Warning: Beat group has only " << beatStocks.size() 
                 << " stocks, less than requested " << sampleSize << endl;
            beatSample = beatStocks;
        }

        // Sample from Meet group
        if (meetStocks.size() >= sampleSize) {
            vector<Stock*> tempMeet = meetStocks;
            std::shuffle(tempMeet.begin(), tempMeet.end(), rng);
            meetSample.assign(tempMeet.begin(), tempMeet.begin() + sampleSize);
        } else {
            cout << "Warning: Meet group has only " << meetStocks.size() 
                 << " stocks, less than requested " << sampleSize << endl;
            meetSample = meetStocks;
        }

        // Sample from Miss group
        if (missStocks.size() >= sampleSize) {
            vector<Stock*> tempMiss = missStocks;
            std::shuffle(tempMiss.begin(), tempMiss.end(), rng);
            missSample.assign(tempMiss.begin(), tempMiss.begin() + sampleSize);
        } else {
            cout << "Warning: Miss group has only " << missStocks.size() 
                 << " stocks, less than requested " << sampleSize << endl;
            missSample = missStocks;
        }

        cout << "Sampling complete:" << endl;
        cout << "  Beat sample: " << beatSample.size() << " stocks" << endl;
        cout << "  Meet sample: " << meetSample.size() << " stocks" << endl;
        cout << "  Miss sample: " << missSample.size() << " stocks" << endl;
    }

}
