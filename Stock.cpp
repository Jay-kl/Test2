/*
Edit history:

11-20-2025: 
    Iris Liu: Implemented test function print()
11-21-2025:
    Charon Tang: Modified print()
11-22-2025:
    Iris Liu: Implemented functions calculateDailyReturns, calculateAbnormalReturns, and getAbnormalReturns
              Replaced all vector<double> with Vector
              Modified print()
11-24-2025：
    Iris Liu: Implemented function getCumulativeReturns
              Made changes to calculateDailyReturns and calculateAbnormalReturns to better implement getCumulativeReturns
*/

#include "Stock.h"
#include <iostream>

using namespace std;
namespace fre {
    void Stock::calculateDailyReturns() {
        for (int i = 0; i < adjClosePrices.size() - 1; i++) {
            if (adjClosePrices[i] <= 0 || adjClosePrices[i+1] <= 0) {
                dailyReturns.push_back(NAN); 
            } else {
                dailyReturns.push_back(log(adjClosePrices[i+1] / adjClosePrices[i]));
            }
        }

        // Test code

        // cout << "daily return:";
        // for (const double value : dailyReturn) {
        //     cout << value << ' ';
        // }
        // cout << endl;

    }

    void Stock::calculateAbnormalReturns(const Vector& IWVreturn) {

        if (dailyReturns.empty()) calculateDailyReturns();
        abnormalReturns = dailyReturns - IWVreturn;

    }

    const Vector& Stock::getAbnormalReturns(const Vector& IWVreturn) { 

        if (abnormalReturns.empty()) calculateAbnormalReturns(IWVreturn);
        return abnormalReturns;
    }

    Vector Stock::getCumulativeReturns() {

        if (dailyReturns.empty()) calculateDailyReturns();
        return cumulativeSum(dailyReturns);
    }

    const Vector& Stock::getAbnormalReturns() const {
        return abnormalReturns;
    }
    
    void Stock::print() const {
        cout << "Ticker: " << ticker << endl;
        cout << "Sector: " << sector << endl;
        cout << "Group: " << group << endl;
        cout << "Announcement Date: " << announceDate << endl;
        cout << "Period Ending: " << periodEnding << endl;
        cout << "Surprise: " << surprise << endl;
        cout << "Surprise%: " << surprisePct << endl;
        cout << "Estimated: " << estimate << endl;
        cout << "Reported: " << reported << endl;
        cout << "Index: " << date_idx << endl;
        cout << "AdjClose" << endl;
        // for (double x : adjClosePrices) {
        // cout << x << " ";
        // }
        // cout << endl;
        // cout << endl;
        // cout << "Abnormal returns" << endl;
        // for (double x : abnormalReturns) {
        // cout << x << " ";
        // }
        cout << endl;
    }
}