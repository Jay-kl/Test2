// to check: stock->getAbnormalReturns();
// GroupManager: how to get the three groups of stocks.



#include "BootstrapEngine_version2.h"
#include "Matrix.h"
#include "GroupManager.h"
#include "Stock.h"

#include <vector>
#include <cstdlib>   // for std::rand, std::srand
#include <ctime>     // for std::time
#include <stdexcept>

namespace fre {

    Vector BootstrapEngine::computeAARForSample(const std::vector<Stock*>& sample, int window) 
    {
        const int length = 2 * window + 1;
        Vector aar(length, 0.0);

        if (sample.empty()) {
            return aar;
        }

        int validCount = 0;
        for (const Stock* stock : sample)
        {
            if (stock == nullptr) {
                continue;
            }

            const Vector& ar = stock->getAbnormalReturns();
            if (static_cast<int>(ar.size()) < length) {
                continue;
            }

            for (int t = 0; t < length; ++t) {
                aar[t] += ar[t];
            }
            ++validCount;
        }

        if (validCount == 0) {
            return Vector(length, 0.0);
        }

        for (int t = 0; t < length; ++t) {
            aar[t] /= static_cast<double>(validCount);
        }
        return aar;
    }

    Vector BootstrapEngine::computeCAARFromAAR(const Vector& aar) 
    {
        Vector caar(aar.size(), 0.0);

        if (aar.empty()) {
            return caar;
        }

        caar[0] = aar[0];
        for (std::size_t t = 1; t < aar.size(); ++t) {
            caar[t] = caar[t - 1] + aar[t];
        }

        return caar;
    }

    Vector BootstrapEngine::computeCAARForSample(const std::vector<Stock*>& sample, int window) 
    {
        Vector aar  = computeAARForSample(sample, window);
        return computeCAARFromAAR(aar);
    }

    // Member function of BootstrapEngine:
    // Randomly sample "sampleSize" stocks from one group (with replacement).
    std::vector<Stock*> BootstrapEngine::sampleStocks(const std::vector<Stock*>& group,int sampleSize) 
    {
        std::vector<Stock*> result;
        // If group is empty or sampleSize is not positive, now just return an empty vector. check！！！！
        if (group.empty() || sampleSize <= 0) {
            return result;
        }

        result.reserve(sampleSize);

        // Use std::rand with std::srand seed (set in runSimulation).
        int groupSize = group.size();

        for (int i = 0; i < sampleSize; ++i) {
            int idx = std::rand() % groupSize;
            result.push_back(group[(idx)]);
        }

        return result;
    }

    // Run the full bootstrap simulation.
    void BootstrapEngine::runSimulation() {
        if (groupMgr == nullptr) {
            throw std::runtime_error("BootstrapEngine::runSimulation: group manager is null");
        }

        std::vector<Stock*>& beatGroup = groupMgr->GetBeatStocks();
        std::vector<Stock*>& meetGroup = groupMgr->GetMeetStocks();
        std::vector<Stock*>& missGroup = groupMgr->GetMissStocks();

        // Seed the random number generator ONCE here.
        std::srand((unsigned int)std::time(nullptr));

        // Each Matrix will store CAAR curves from B bootstrap samples.
        // assume Matrix is defined as: typedef std::vector<Vector> Matrix; in Matrix.h. check！！！！
        Matrix beatCAARSamples;
        Matrix meetCAARSamples;
        Matrix missCAARSamples;

        beatCAARSamples.reserve(B);
        meetCAARSamples.reserve(B);
        missCAARSamples.reserve(B);

        // Repeat the bootstrap process B times.
        for (int b = 0; b < B; ++b) {
            // 1) Sample stocks from each group.
            std::vector<Stock*> beatSample = sampleStocks(beatGroup, sampleSize);
            std::vector<Stock*> meetSample = sampleStocks(meetGroup, sampleSize);
            std::vector<Stock*> missSample = sampleStocks(missGroup, sampleSize);

            // 2) Compute CAAR for each sampled group.
            Vector beatCAAR = computeCAARForSample(beatSample, N);
            Vector meetCAAR = computeCAARForSample(meetSample, N);
            Vector missCAAR = computeCAARForSample(missSample, N);

            // 3) Store these CAAR curves.
            beatCAARSamples.push_back(beatCAAR);
            meetCAARSamples.push_back(meetCAAR);
            missCAARSamples.push_back(missCAAR);
        }

        auto computeStats = [](const Matrix& samples, Vector& meanOut, Vector& stdOut) {
            if (samples.empty()) {
                meanOut.clear();
                stdOut.clear();
                return;
            }

            meanOut = calcMean(samples);
            if (samples.size() < 2) {
                stdOut.assign(meanOut.size(), 0.0);
            } else {
                stdOut = calcStdDev(samples);
            }
        };

        computeStats(beatCAARSamples, beatAvgCAAR, beatStdCAAR);
        computeStats(meetCAARSamples, meetAvgCAAR, meetStdCAAR);
        computeStats(missCAARSamples, missAvgCAAR, missStdCAAR);
    }

} // namespace fre