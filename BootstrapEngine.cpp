#include "BootstrapEngine.h"
#include "Matrix.h"
#include <stdexcept>
#include <cstdlib>      // for rand, srand
#include <ctime>        // for time

#include "EventStudyUtils.h"

using std::size_t;

namespace fre
{
    // Constructor: just store the pointer; BenchmarkIWV and curl are default constructed. Results containers are initially empty.
    BootstrapEngine::BootstrapEngine(GroupManager* mgr): groupMgr(mgr)
    {
        if (groupMgr == nullptr)
        {
            throw std::runtime_error("Error from BootstrapEngine Constructor: groupMgr is null.");
        }

        std::srand(std::time(NULL));

        resultsMatrix.resize(3, std::vector<Vector>(4)); 
    }

    // Initialize IWV benchmark.
    // Fetch a broad date range and then compute daily returns.
    void BootstrapEngine::InitBenchmark()
    {

        // Check if already initialized or not, if yes, skip initialization
        if (benchmarkIWV.GetSortedDates().empty() == false)
        {
            return;
        }

        std::string ticker = "IWV";
        std::string text = curl.FetchPriceData(ticker, searchStartDate, searchEndDate);

        EodCurl::ParseToStock(text, benchmarkIWV);
        benchmarkIWV.CalculateDailyReturns();
    }

    // Ensure each stock in the group has price data and daily returns. If a Stock already has non-empty SortedDates, assume it is populated.
    void BootstrapEngine::PopulatePriceData(std::vector<Stock*>& group)
    {
        // For each stock in the group...
        for (std::size_t i = 0; i < group.size(); ++i)
        {
            Stock* pStock = group[i];
            // if null, skip
            if (pStock == nullptr)
            {
                continue;
            }

            // if already has data, skip
            if (pStock->GetSortedDates().empty() == false)
            {
                // Already has data
                continue;
            }

            std::string ticker = pStock->GetTicker();
            std::string text   = curl.FetchPriceData(ticker, searchStartDate, searchEndDate);

            // Fetch price data for the stock
            EodCurl::ParseToStock(text, *pStock);
            pStock->CalculateDailyReturns();
        }
    }

    /*
    Given a group of stocks (e.g. Beat or Meet or Miss), build one CAAR curve from a single bootstrap sample. Steps are:
    1.For each stock in the sample, build its AR(-N,...,+N) using BuildAbnormalReturns.
    2.Cross-sectional average -> AAR.
    3.Cumulate AAR -> CAAR.
    */
    void BootstrapEngine::CalculateBatchMetrics(const std::vector<Stock*>& group, int N, Vector& outAAR, Vector& outCAAR)
    {
        int windowSize = 2 * N + 1;
        Vector sumAAR(windowSize, 0.0); 
        int validCount = 0;

        for (Stock* pStock : group)
        {
            // if pStock is null, skip
            if (pStock == nullptr) 
                continue;

            Vector ar;

            // if cannot build abnormal returns, skip
            if (BuildAbnormalReturns(*pStock, benchmarkIWV, N, ar) == false) 
                continue;

            // if abnormal returns size is incorrect, skip
            if (ar.size() != windowSize) 
                continue;

            // accumulate
            sumAAR = sumAAR + ar;
            validCount++;
        }

        // If no valid stock (for real?), throw error
        if (validCount == 0)
        {
            throw std::runtime_error("BootstrapEngine::CalculateBatchMetrics: no valid stock in this sample.");
        }

        // calculate AAR and CAAR
        outAAR = sumAAR / validCount; // !!!! Check if Matrix.h overloads Vector / double
        outCAAR = MatrixUtils::CumulativeSum(outAAR);
    }

        // If only less than 10 valid stocks, throw error
        if (validCount < 10)
        {
            throw std::runtime_error(
                "BootstrapEngine::CalculateBatchMetrics: too few valid stocks in this sample."
            );
        }


    /*
    ---- HERE is the Main bootstrap simulation function -----

    For each group (Beat/Meet/Miss):
    Repeat 40 bootstrap iterations
    Each iteration: random sample 30 stocks, calculate CAAR curve
    Collect 40 CAAR curves into a Matrix
    Take column mean -> Avg CAAR
    Take column std  -> Std CAAR
    */
    void BootstrapEngine::RunSimulation(int N)
    {
        // check if groupMgr is empty
        if (groupMgr == nullptr)
        {
            throw std::runtime_error("Error from BootstrapEngine::RunSimulation: groupMgr is null.");
        }

        CalculateGlobalDateRange(*groupMgr, N, searchStartDate, searchEndDate);

        // Ensure benchmark is initialized
        InitBenchmark();

        // get references to the all 3 groups
        const std::vector<Stock*>& beatGroup = groupMgr->GetBeatGroup();
        const std::vector<Stock*>& meetGroup = groupMgr->GetMeetGroup();
        const std::vector<Stock*>& missGroup = groupMgr->GetMissGroup();

        RunSimulationForGroup("Beat", beatGroup, N);
        RunSimulationForGroup("Meet", meetGroup, N);
        RunSimulationForGroup("Miss", missGroup, N);
    }


    int BootstrapEngine::GetGroupIndex(const std::string& groupType) const
    {
        if (groupType == "Beat") 
            return BEAT_IDX;

        if (groupType == "Meet") 
            return MEET_IDX;

        if (groupType == "Miss") 
            return MISS_IDX;

        return -1;
    }

    
    void BootstrapEngine::RunSimulationForGroup(const std::string& label, const std::vector<Stock*>& CurrentGroup, int N)
    {
            // if the group is empty...
            if (CurrentGroup.empty())
            {
                // We leave avgCAAR and stdCAAR for this label empty
                std::cerr << "Warning: Group " << label << " is empty." << std::endl;
                
                return;
            }

            // identify row index
            int rowIdx = GetGroupIndex(label);
    
            // if not found...
            if (rowIdx == -1)
            {
                std::cerr << "Error: Unknown group label " << label << " in RunSimulationForGroup." << std::endl;
                return;
            }

            
            Matrix aarSamples; 
            Matrix caarSamples; 
            aarSamples.reserve(40);
            caarSamples.reserve(40);


            int numSuccess  = 0;       // number of successful samples collected
            int attempts    = 0;       // total attempts (of course including failures)
            int maxAttempts = 200;     // safety limit to avoid infinite loop

            while (numSuccess < 40 && attempts < maxAttempts)
            {
                attempts++;

                // sample 30 stocks from this group
                std::vector<Stock*> sample = GroupManager::SampleStocks(CurrentGroup, 30);

                // make sure they have price data & returns, if not, fetch them
                PopulatePriceData(sample);

                try
                {
                    // calculate AAR and CAAR for this sample
                    Vector batchAAR;
                    Vector batchCAAR;

                    CalculateBatchMetrics(sample, N, batchAAR, batchCAAR);
                    
                    // if success, store the results
                    aarSamples.push_back(batchAAR);
                    caarSamples.push_back(batchCAAR);
                    numSuccess++; // only count success
                }   
                
                catch (const std::runtime_error& e)
                {
                    // if not enough valid stocks, log warning and resample
                    std::cerr << "Warning for group " << label << ": "
                            << e.what()
                            << " Resampling this bootstrap draw." << std::endl;

                    // In this case, no increment numSuccess, this round is discarded and resampled
                }
            }
            
            // Worst case: if no successful samples, leave results empty
            if (numSuccess == 0)
            {
                std::cerr << "Error: no successful bootstrap samples for group "
                        << label << ". Results will be left empty for this group."
                        << std::endl;

                resultsMatrix[rowIdx][AVG_AAR].clear();
                resultsMatrix[rowIdx][STD_AAR].clear();
                resultsMatrix[rowIdx][AVG_CAAR].clear();
                resultsMatrix[rowIdx][STD_CAAR].clear();
                return;
            }


            // Less worse case :) if reached max attempts but still less than 40 samples, give a general warning but still use the current samples for statistics
            if (numSuccess < 40)
            {
                std::cerr << "Warning: only " << numSuccess
                        << " successful bootstrap samples for group "
                        << label << " after " << attempts << " attempts."
                        << std::endl;
            }


            // whichever case, we now have some valid samples in aarSamples and caarSamples
            // so compute mean and std of AAR and CAAR from the collected samples
            Vector meanAAR = MatrixUtils::ColumnMean(aarSamples);
            Vector stdAAR  = MatrixUtils::ColumnStdDev(aarSamples, meanAAR);

            Vector meanCAAR = MatrixUtils::ColumnMean(caarSamples);
            Vector stdCAAR  = MatrixUtils::ColumnStdDev(caarSamples, meanCAAR);

            // store results
            resultsMatrix[rowIdx][AVG_AAR]  = meanAAR;
            resultsMatrix[rowIdx][STD_AAR]  = stdAAR;
            resultsMatrix[rowIdx][AVG_CAAR] = meanCAAR;
            resultsMatrix[rowIdx][STD_CAAR] = stdCAAR;
        }
    

    // Cutie Getters ^_^
    Vector BootstrapEngine::GetAvgAAR(std::string& groupType) const
    {
        int idx = GetGroupIndex(groupType);
        if (idx == -1) 
            return Vector(); // return empty vector if invalid

        return resultsMatrix[idx][AVG_AAR];
    }

    Vector BootstrapEngine::GetStdAAR(std::string& groupType) const
    {
        int idx = GetGroupIndex(groupType);
        if (idx == -1) 
            return Vector();

        return resultsMatrix[idx][STD_AAR];
    }

    Vector BootstrapEngine::GetAvgCAAR(std::string& groupType) const
    {
        int idx = GetGroupIndex(groupType);
        if (idx == -1) 
            return Vector();

        return resultsMatrix[idx][AVG_CAAR];
    }

    Vector BootstrapEngine::GetStdCAAR(std::string& groupType) const
    {
        int idx = GetGroupIndex(groupType);
        if (idx == -1) 
            return Vector();
            
        return resultsMatrix[idx][STD_CAAR];
    }

    const std::vector<std::vector<Vector>>& BootstrapEngine::GetResultsMatrix() const 
    {
        return resultsMatrix;
    }

} 
