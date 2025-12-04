#include <cctype>
#include <iostream>
#include <iomanip>
#include <map>
#include <stdexcept>
#include <string>
#include <sstream>

#include "BootstrapEngine_version2.h"
#include "DataLoader.h"
#include "GroupManager.h"
#include "Market.h"
#include "Stock.h"
#include "gnuplot.h"

using fre::Vector;

namespace {

void computeAbnormalReturnsForUniverse(std::map<std::string, fre::Stock>& stocks,
                                       fre::Market& market,
                                       int N) {
    std::size_t success = 0;
    std::size_t skipped = 0;
    const std::size_t total = stocks.size();
    std::size_t processed = 0;

    auto updateProgress = [&](std::size_t done) {
        if (total == 0) return;
        const int width = 40;
        double ratio = static_cast<double>(done) / static_cast<double>(total);
        int filled = static_cast<int>(ratio * width);
        std::ostringstream percentStream;
        percentStream << std::fixed << std::setprecision(2) << (ratio * 100.0);
        std::cout << "\rBuilding abnormal returns ["
                  << std::string(filled, '#')
                  << std::string(width - filled, ' ')
                  << "] "
                  << std::setw(6) << percentStream.str() << "% "
                  << "(" << done << "/" << total << ")" << std::flush;
    };

    if (total > 0) {
        std::cout << "Building abnormal returns..." << std::endl;
        updateProgress(0);
    }

    for (auto& kv : stocks) {
        fre::Stock& stock = kv.second;
        try {
            if (stock.getIdx() < N) {
                ++skipped;
                continue;
            }

            const Vector& prices = stock.getadjClosePrices();
            if (prices.empty()) {
                ++skipped;
                continue;
            }

            Vector iwvWindow = market.getIWVreturn(stock.getIdx(), N);
            stock.getAbnormalReturns(iwvWindow);
            ++success;
        } catch (const std::exception&) {
            ++skipped;
        }
        ++processed;
        updateProgress(processed);
    }

    if (total > 0) {
        std::cout << std::endl;
    }

    std::cout << "Prepared abnormal returns for " << success
              << " stocks (skipped " << skipped << ")\n";
}

void printGroupStats(const std::string& label,
                     const Vector& mean,
                     const Vector& stdev,
                     int N) {
    std::cout << "\n[" << label << " Group]\n";
    if (mean.empty()) {
        std::cout << "  No CAAR data available for this group.\n";
        return;
    }

    auto printDay = [&](int day) {
        int idx = day + N;
        if (idx < 0 || idx >= static_cast<int>(mean.size())) {
            return;
        }
        double sigma = stdev.empty() ? 0.0 : stdev[idx];
        std::cout << "  Day " << std::setw(3) << day << ": "
                  << std::fixed << std::setprecision(6) << mean[idx]
                  << "   (std " << sigma << ")\n";
    };

    printDay(-N);
    printDay(-30);
    printDay(-1);
    printDay(0);
    printDay(1);
    printDay(30);
    printDay(N);
}

} // namespace

int main() {
    const std::string earningsFile = "Russell3000EarningsAnnouncements.csv";
    const std::string sectorFile   = "iShares-Russell-3000-ETF_fund.csv";

    const int N = 60;
    const int sampleSize = 30;
    const int bootstrapIterations = 40;

    try {
        std::cout << "Loading earnings and sector files..." << std::endl;
        std::map<std::string, fre::Stock> allStocks =
            fre::CreateStocksMap(earningsFile, sectorFile);
        if (allStocks.empty()) {
            throw std::runtime_error("No stocks were loaded from the CSV files.");
        }
        std::cout << "Loaded " << allStocks.size() << " tickers.\n";

        std::cout << "Downloading adjusted prices (this may take several minutes)...\n";
        fre::AddAdjPrice(allStocks, N, true);
        std::cout << "Price download completed.\n";

        std::cout << "Partitioning universe into Beat / Meet / Miss groups...\n";
        fre::GroupManager groupMgr(allStocks);
        groupMgr.partition();

        std::cout << "Fetching IWV benchmark returns...\n";
        fre::Market market;
        computeAbnormalReturnsForUniverse(allStocks, market, N);

        std::cout << "Running bootstrap (" << bootstrapIterations
                  << " iterations, sample size " << sampleSize << ")...\n";
        fre::BootstrapEngine engine(&groupMgr, N, sampleSize, bootstrapIterations);
        engine.runSimulation();

        printGroupStats("Beat", engine.getBeatAvgCAAR(), engine.getBeatStdCAAR(), N);
        printGroupStats("Meet", engine.getMeetAvgCAAR(), engine.getMeetStdCAAR(), N);
        printGroupStats("Miss", engine.getMissAvgCAAR(), engine.getMissStdCAAR(), N);

        std::cout << "\nPlot CAAR curves with gnuplot? (y/n): ";
        char answer = 'n';
        std::cin >> answer;
        if (std::tolower(static_cast<unsigned char>(answer)) == 'y') {
            fre::plotCAARForThreeGroups(engine.getBeatAvgCAAR(),
                                        engine.getMeetAvgCAAR(),
                                        engine.getMissAvgCAAR(),
                                        N);
        }

        std::cout << "Program finished successfully.\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << std::endl;
        return 1;
    }
}

