#pragma once

#include <map>
#include <string>
#include "GroupManager.h"
#include "EodCurl.h" // unfinished part
#include "Matrix.h"
#include "Stock.h"
#include <vector> 

namespace fre
{
    class BootstrapEngine
    {
    private:
        // Reference to GroupManager
        GroupManager* groupMgr;

        // EOD historical data fetcher
        EodCurl curl;

        // Store benchmark IWV stock data
        Stock benchmarkIWV;

        // for each group type ("Beat", "Meet", "Miss"), store avgCAAR and stdCAAR
        std::vector<std::vector<Vector>> resultsMatrix;

        // Enums for indexing resultsMatrix
        enum GroupIndex { BEAT_IDX = 0, MEET_IDX = 1, MISS_IDX = 2 };
        enum StatIndex  { AVG_AAR = 0, STD_AAR = 1, AVG_CAAR = 2, STD_CAAR = 3 };

        // Get group index from string
        int GetGroupIndex(std::string& groupType) const;

        // Ensure each stock has price data
        void PopulatePriceData(std::vector<Stock*>& group);

        // Calculate AAR and CAAR for a group of stocks
        void CalculateBatchMetrics(const std::vector<Stock*>& group, int N, Vector& outAAR, Vector& outCAAR);

        // run bootstrap simulation for a single group ("Beat" / "Meet" / "Miss")
        void RunSimulationForGroup(const std::string& label, const std::vector<Stock*>& group, int N);

        // Date range for price data fetching
        std::string searchStartDate;
        std::string searchEndDate;


    public:
        // Constructor ^_^
        BootstrapEngine(GroupManager* mgr);

        // Initialize benchmark IWV data
        void InitBenchmark();

        // Run bootstrap simulation with N times
        void RunSimulation(int N);

        // Getters for the full results matrix
        const std::vector<std::vector<Vector>>& GetResultsMatrix() const;

        // Getters for specific group results
        Vector GetAvgAAR(const std::string& group) const;
        Vector GetStdAAR(const std::string& group) const;
        Vector GetAvgCAAR(const std::string& group) const;
        Vector GetStdCAAR(const std::string& group) const;

        int GetGroupIndex(const std::string& groupType) const;

    };
}

