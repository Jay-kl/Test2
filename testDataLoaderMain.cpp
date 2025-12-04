#include "DataLoader.h"
#include "Stock.h"
#include "Market.h"
#include <iostream>
#include <map>
using namespace std;
using namespace fre;


// Test code for DataLoader
int main() {
    int N = 60; // testing purpose

    // Map containing all stocks

    map<string, Stock> allStocks = CreateStocksMap("Russell3000EarningsAnnouncements.csv",
    "iShares-Russell-3000-ETF_fund.csv");

    // Map containing only one stock
    map<string, Stock> oneStock = TestMap();

    // AddAdjPrice(allStocks, N);
    AddAdjPrice(oneStock, N);

    Market IWV; 

    // Stock stock = allStocks["WERN"];
    Stock stock = oneStock["WERN"];
    vector<double> IWVreturn = IWV.getIWVreturn(stock.getIdx(), N);
    Vector AR = stock.getAbnormalReturns(IWVreturn);
    Vector CR = stock.getCumulativeReturns();
    cout << "AR: " << endl << AR << endl;
    cout << "Cumulative Daily Returns: " << endl << CR;
    // stock.print();

    cout << "Number of stocks loaded: " << oneStock.size() << endl;
    return 0;
}

/*
Compile and run:
    g++ -std=c++11 testDataLoaderMain.cpp DataLoader.cpp Stock.cpp CurlLoader.cpp Matrix.cpp Market.cpp -o main -lcurl
    ./main
*/
