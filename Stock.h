/*
Edit history:

11-20-2025: 
    Iris Liu: Created Stock class with private data fields and public default constructor, 
              getters and setters, and a test function print()
11-21-2025:
    Charon Tang: Added functions setadjClosePrices, getannounceDate, getadjClosePrices
                 Put everything under namespace fre
11-22-2025:
    Iris Liu: Added functions calculateDailyReturns, calculateAbnormalReturns, and getAbnormalReturns
              Replaced all vector<double> with Vector
              Added private Stock field date_idx
              Set group to be initialized as "Outlier, no group assigned"
11-24-2025：
    Iris Liu: Added a function getCumulativeReturns
              Moved calculateDailyReturns and calculateAbnormalReturns to private 
              as they are intended to be used internally
*/


// Stock class
#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include "Matrix.h"

using namespace std;
namespace fre {
    class Stock {
    private:
        string ticker; // stock symbol
        string sector;
        string group;
        string announceDate;
        string periodEnding;
        double surprise;
        double surprisePct;
        double estimate;
        double reported;
        
        int date_idx; // Store the location of the business day closest to announcement day

        Vector adjClosePrices; 
        Vector abnormalReturns;
        Vector dailyReturns;

        // Fills in dailyReturns and abnormalReturns
        void calculateDailyReturns();
        void calculateAbnormalReturns(const Vector& IWVreturn);

    public:
        // Constructors
        Stock() : ticker(""), sector(""), group("Outlier, no group assigned"), announceDate(""), periodEnding(""),
            surprise(0.0), surprisePct(0.0), estimate(0.0), reported(0.0), date_idx(-1) {}
        

        // Setters
        void setTicker(const string& t) { ticker = t; }
        void setSector(const string& s) { sector = s; }
        void setEstimate(double e) { estimate = e; }
        void setReported(double r) { reported = r; }
        void setSurprise(double s) { surprise = s; }
        void setSurprisePct(double pct) { surprisePct = pct; }
        void setAnnounceDate(const string& d) { announceDate = d; }
        void setPeriodEnding(const string& p) { periodEnding = p; }
        void setGroup(const string& g) { group = g; }
        void setadjClosePrices(const Vector &r){adjClosePrices = r; }
        void setIdx(int i) { date_idx = i; }

        // Getters
        const string& getTicker() const { return ticker; }
        const string& getSector() const { return sector; }
        const string& getGroup() const { return group; }
        double getSurprisePct() const { return surprisePct; }
        const string& getannounceDate() {return announceDate;}
        const Vector& getadjClosePrices(){return adjClosePrices;}
        int getIdx() { return date_idx; }
        const Vector& getAbnormalReturns(const Vector& IWVreturn);
        const Vector& getAbnormalReturns() const;
        Vector getCumulativeReturns();

        // Test use only
        void print() const;

    };
}
