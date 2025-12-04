/*
Edit history:

11-20-2025: 
    Iris Liu: Implemented functions ReadEarningsCSV, AddSectorInfo, and CreateStocksMap
11-21-2025:
    Charon Tang: Implemented function AddAdjPrice
                 Put everything under namespace fre
11-22-2025:
    Iris Liu: Implemented the test function TestMap

*/

#include "DataLoader.h"
#include "CurlLoader.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>

using namespace std;

/*
Reads Russell3000EarningsAnnouncements.csv
Creates a Stock object for each stock and fills in ticker, estimate,
reported earnings, surprse, surprise %, announcement date, and period ending
Stores Stock objects in a map with stock ticker as the key
*/
namespace fre {
    void ReadEarningsCSV(map<string, Stock>& stockMap, const string& filename) {
        ifstream file(filename);
        string line;
        getline(file, line); // Skip header

        // Reads file line by line
        while (getline(file, line)) {
            stringstream ss(line);
            string ticker, date, periodEnding, estStr, repStr, surpriseStr, surprisePctStr;

            getline(ss, ticker, ',');
            getline(ss, date, ',');
            getline(ss, periodEnding, ',');
            getline(ss, estStr, ',');
            getline(ss, repStr, ',');
            getline(ss, surpriseStr, ',');
            getline(ss, surprisePctStr, ',');

            if (ticker.empty() || date.empty() || periodEnding.empty() ||
                estStr.empty() || repStr.empty() ||
                surpriseStr.empty() || surprisePctStr.empty()) {
                continue;
            }

            Stock stock;
            stock.setTicker(ticker);
            stock.setAnnounceDate(date);
            stock.setPeriodEnding(periodEnding);
            stock.setEstimate(stod(estStr));
            stock.setReported(stod(repStr));
            stock.setSurprise(stod(surpriseStr));
            stock.setSurprisePct(stod(surprisePctStr));
            stockMap[ticker] = stock;
        }
    }

    // Adds sector information to each Stock object in the stock map
    // by matching stock tickers from iShares-Russell-3000-ETF_fund.csv
    void AddSectorInfo(map<string, Stock>& stockMap, const string& filename) {
        ifstream file(filename);
        string line;
        getline(file, line); // Skip header

        while (getline(file, line)) {
            stringstream ss(line);
            string ticker, name, sector;
            getline(ss, ticker, ',');
            getline(ss, name, ',');
            getline(ss, sector, ',');

            // Only update if ticker exists
            map<string, Stock>::iterator it = stockMap.find(ticker);
            if (it != stockMap.end()) it->second.setSector(sector);
        }
    }


    // function for getting the adjusted price for each stock
    void AddAdjPrice(map<string, Stock>& stockMap, int N, bool showProgress){

        const string api_token_file = "api_token.txt";
        const string url_common = "https://eodhistoricaldata.com/api/eod/";
        vector<string> AllBusinessDate;
        allbusinessdate(AllBusinessDate);
        vector<string> AllDate;
        alldate(AllDate);
        const size_t total = stockMap.size();

        if (total == 0) {
            return;
        }

        vector<pair<string, Stock*>> entries;
        entries.reserve(total);
        for (auto& kv : stockMap) {
            entries.emplace_back(kv.first, &kv.second);
        }

        std::atomic<size_t> processed{0};
        std::atomic<size_t> skippedRange{0};
        std::mutex progressMutex;

        auto updateProgress = [&](size_t done) {
            if (!showProgress || total == 0) return;
            const int width = 40;
            double ratio = static_cast<double>(done) / static_cast<double>(total);
            int filled = static_cast<int>(ratio * width);
            ostringstream percentStream;
            percentStream << fixed << setprecision(2) << (ratio * 100.0);
            std::lock_guard<std::mutex> lock(progressMutex);
            cout << "\rDownloading adjusted prices ["
                 << string(filled, '#')
                 << string(width - filled, ' ')
                 << "] "
                 << setw(6) << percentStream.str() << "% "
                 << "(" << done << "/" << total << ")" << flush;
        };

        if (showProgress && total > 0) {
            cout << "Downloading adjusted prices..." << endl;
            updateProgress(0);
        }

        unsigned int threadCount = std::thread::hardware_concurrency();
        if (threadCount == 0) {
            threadCount = 4;
        }
        threadCount = std::min<unsigned int>(threadCount, static_cast<unsigned int>(total));
        if (threadCount == 0) {
            threadCount = 1;
        }

        auto worker = [&](size_t startIdx, size_t endIdx) {
            vector<string> localStartEndDate(2);
            for (size_t i = startIdx; i < endIdx; ++i) {
                const string& ticker = entries[i].first;
                Stock* stock = entries[i].second;

                int idx = GetStartEndDate(AllBusinessDate, AllDate, localStartEndDate, stock, N);
                if (idx >= 0) {
                    Vector AdjVector;
                    CurlAdjPrice(api_token_file, url_common, localStartEndDate[0], localStartEndDate[1], ticker, AdjVector);
                    stock->setadjClosePrices(AdjVector);
                } else {
                    skippedRange.fetch_add(1, std::memory_order_relaxed);
                }

                size_t done = processed.fetch_add(1, std::memory_order_relaxed) + 1;
                updateProgress(done);
            }
        };

        vector<thread> workers;
        workers.reserve(threadCount);
        size_t chunkSize = (total + threadCount - 1) / threadCount;
        for (unsigned int t = 0; t < threadCount; ++t) {
            size_t startIdx = t * chunkSize;
            if (startIdx >= total) break;
            size_t endIdx = std::min(total, startIdx + chunkSize);
            workers.emplace_back(worker, startIdx, endIdx);
        }

        for (thread& th : workers) {
            if (th.joinable()) {
                th.join();
            }
        }

        if (showProgress && total > 0) {
            std::lock_guard<std::mutex> lock(progressMutex);
            cout << endl;
            size_t skipped = skippedRange.load();
            if (skipped > 0) {
                cout << "Skipped " << skipped << " tickers due to insufficient price history." << endl;
            }
        }
    }


    // Wrapper function that calls ReadEarningsCSV and AddSectorInfo to read earnings and sector CSVs
    // Returns a fully populated map<string, Stock> 
    map<string, Stock> CreateStocksMap(const string& earningsCSV, const string& sectorCSV) {
        map<string, Stock> stockMap;
        ReadEarningsCSV(stockMap, earningsCSV);
        AddSectorInfo(stockMap, sectorCSV);
        return stockMap;
    }

    // Test map with only one stock
    map<string, Stock> TestMap() {
        Stock stock;
        stock.setTicker("WEN");
        stock.setAnnounceDate("2025-05-02");

        // stock.setIdx(103); 
        // Vector price = {
        //     12.451, 12.4705, 12.2659, 12.1782, 12.1684,
        //     12.2269, 12.1977, 11.5644, 11.4572, 11.808, 11.6911
        // };
        // stock.setadjClosePrices(price);
        
        map<string, Stock> allStocks;
        allStocks["WEN"] = stock;
        return allStocks;
    }
}