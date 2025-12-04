#include "EventStudyUtils.h"
#include <ctime>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <iostream>

namespace fre
{
    bool BuildAbnormalReturns(const Stock& stock,
                              const Stock& benchmark,
                              int N,
                              Vector& ar)
    {
        const std::vector<std::string>& sDates  = stock.GetSortedDates();
        const Vector&              sRets   = stock.GetDailyReturns();
        const std::vector<std::string>& bDates  = benchmark.GetSortedDates();
        const Vector&              bRets   = benchmark.GetDailyReturns();

        // check for empty data
        if (sDates.empty() || bDates.empty())
        {
            return false;
        }

        // Locate Day 0 on the stock timeline, Day 0 = first trading date >= announceDate
        const std::string& annDate = stock.GetAnnounceDate();

        int idx0Stock = -1;

        int nStockDates = static_cast<int>(sDates.size());
        for (int k = 0; k < nStockDates; ++k)
        {
            if (sDates[k] >= annDate)
            {
                idx0Stock = k;
                break;
            }
        }
        if (idx0Stock == -1)
        {
            // No trading date on or after the announcement date
            return false;
        }

        const std::string& day0Date = sDates[idx0Stock];

        // Locate the same Day 0 on the benchmark timeline
        int idx0Bench = -1;

        int nBenchDates = static_cast<int>(bDates.size());
        for (int k = 0; k < nBenchDates; ++k)
        {
            if (bDates[k] >= day0Date)
            {
                idx0Bench = k;
                break;
            }
        }
        if (idx0Bench == -1)
        {
            // Benchmark does not have data on / after that date
            return false;
        }

        // dailyReturns[k] = ln(P[k+1] / P[k]), so the return for Day0 (ending at day0Date) is located at index "idx0Stock - 1", which is the same for benchmark.
        int idx0RetStock = idx0Stock - 1;
        int idx0RetBench = idx0Bench - 1;

        if (idx0RetStock < 0 || idx0RetBench < 0)
        {
            // if Day0 is the first date, no return can be computed
            return false;
        }

        // Check we have enough room on both sides to build [-N, +N]
        int nStockRets = static_cast<int>(sRets.size());
        int nBenchRets = static_cast<int>(bRets.size());

        // Check we have enough room on both sides in RETURN space to build [-N, +N]
        int idxStartRetStock = idx0RetStock - N;
        int idxEndRetStock   = idx0RetStock + N;
        
        int idxStartRetBench = idx0RetBench - N;
        int idxEndRetBench   = idx0RetBench + N;

        if (idxStartRetStock < 0 || idxEndRetStock >= nStockRets)
        {
            return false;
        }
        if (idxStartRetBench < 0 || idxEndRetBench >= nBenchRets)
        {
            return false;
        }

        // Build AR_t = R_it - R_mt over t = -N,...,+N
        int windowSize = 2 * N + 1;
        ar.assign(windowSize, 0.0);

        for (int offset = -N; offset <= N; ++offset)
        {
            int pos = offset + N;

            int idxRetStock = idx0RetStock + offset;
            int idxRetBench = idx0RetBench + offset;

            double rit = sRets[idxRetStock];
            double rmt = bRets[idxRetBench];

            ar[pos] = rit - rmt;
        }

        return true;
    }





    // Here is Another Helper to shift a date string "YYYY-MM-DD" by a number of days.
    std::string ShiftDate(const std::string& dateStr, int daysOffset)
    {
        std::tm t = {};
        std::istringstream ss(dateStr);
        ss >> std::get_time(&t, "%Y-%m-%d");
        
        if (ss.fail()) 
            return dateStr; // parsing failed, return original

        t.tm_mday += daysOffset;
        std::mktime(&t); // automatically handle overflow

        std::ostringstream oss;
        oss << std::put_time(&t, "%Y-%m-%d");

        return oss.str();
    }

    // Rest part of this "another helper", calculate a global date range [outStart, outEnd] that covers all announcement dates in all 3 groups, with a buffer of (N*2 + 30) days on both sides.
    void CalculateGlobalDateRange(const GroupManager& mgr, int N, 
                                         std::string& outStart, std::string& outEnd)
    {
        std::string minDate = "9999-12-31";
        std::string maxDate = "0000-01-01";

        // a small helper logic to traverse
        auto checkGroup = [&](const std::vector<Stock*>& group) {
            for (size_t i = 0; i < group.size(); ++i)
            {
                if (group[i]) {
                    std::string d = group[i]->GetAnnounceDate();
                    if (!d.empty()) {
                        if (d < minDate) minDate = d;
                        if (d > maxDate) maxDate = d;
                    }
                }
            }
        };

        checkGroup(mgr.GetBeatGroup());
        checkGroup(mgr.GetMeetGroup());
        checkGroup(mgr.GetMissGroup());


        // insurance: some default range
        if (minDate > maxDate) {
            minDate = "2024-01-01";
            maxDate = "2025-11-01";
        }

        // add buffer
        int buffer = N * 2 + 30;

        outStart = ShiftDate(minDate, -buffer);
        outEnd   = ShiftDate(maxDate, buffer);
        
        std::cout << "Smart Date Range: " << outStart << " to " << outEnd << std::endl;
    }
}