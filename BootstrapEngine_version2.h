#pragma once

#include <vector>
#include "GroupManager.h"
#include "Matrix.h"
#include "Stock.h"


namespace fre {

/*
Assumes that each Stock already has price / return data inside.
The engine only does:
    1) Random sampling of stocks within each group (beat / meet / miss).
    2) Calls event-study helper functions to compute CAAR for that sample.
    3) Repeats this B times (bootstrap).
    4) Computes the average CAAR and CAAR standard deviation for each group.
*/
    class BootstrapEngine {
    private:
        // Pointer to the GroupManager which owns all stock groups.
        GroupManager* groupMgr;


        int N;   // Event window.
        int B;  // Number of bootstrap iterations.
        int sampleSize; // number of stocks sampled in each group

        // Expected CAAR (mean CAAR) for each group.
        Vector beatAvgCAAR;
        Vector meetAvgCAAR;
        Vector missAvgCAAR;

        // Standard deviation of CAAR for each group.
        Vector beatStdCAAR;
        Vector meetStdCAAR;
        Vector missStdCAAR;

        // Randomly sample 30 stocks from one group with replacement.(sector? can be one sector only?)
        // The input group is a vector of pointers to Stock objects.
        std::vector<Stock*> sampleStocks(
            const std::vector<Stock*>& group,
            int sampleSize
        );

        Vector computeAARForSample(const std::vector<Stock*>& sample, int N);
        Vector computeCAARFromAAR(const Vector& aar);
        Vector computeCAARForSample(const std::vector<Stock*>& sample, int N);

    public:
        // the group manager, the event window N, and the number of bootstrap iterations B.
        BootstrapEngine(GroupManager* mgr,int N_,int sampleSize_ = 30,int B_ = 40)
            : groupMgr(mgr),N(N_),B(B_),sampleSize(sampleSize_) {}

        /*
        Run the full bootstrap simulation.
        For each group (beat / meet / miss):
            Repeat 40 times:
                1) Sample stocks from that group.
                2) Compute CAAR for this sample (call helper functions).
                3) Store the CAAR result in a matrix (one row per sample).
        assume Use calcMean and calcStdDev from Matrix.h to get the average CAAR and CAAR standard deviation？
        */
        void runSimulation();

        // Getters: used later for printing results or plotting with gnuplot.

        
        const Vector& getBeatAvgCAAR() const { return beatAvgCAAR; }
        const Vector& getMeetAvgCAAR() const { return meetAvgCAAR; }
        const Vector& getMissAvgCAAR() const { return missAvgCAAR; }

        const Vector& getBeatStdCAAR() const { return beatStdCAAR; }
        const Vector& getMeetStdCAAR() const { return meetStdCAAR; }
        const Vector& getMissStdCAAR() const { return missStdCAAR; }
    };

} // namespace fre