#pragma once

#include <string>
#include <vector>
#include "Matrix.h"
#include "Stock.h" 


#include "GroupManager.h"



namespace fre
{
    /*
    A Helper, build abnormal returns for a single stock over [-N, +N]
    Day 0 is defined as the first trading day whose date >= announce date.

    If we cannot find a valid event window (too close to the beginning / end, or no matching benchmark dates), this function returns false and 'ar' will be left unchanged.
    */
    bool BuildAbnormalReturns(const Stock& stock, const Stock& benchmark, int N, Vector& ar);
    

    
    /*
    Another Helper to shift a date string "YYYY-MM-DD" by a number of days.
    */
    std::string ShiftDate(const std::string& dateStr, int daysOffset);

    /*
    Rest part of this "another helper", calculate a global date range [outStart, outEnd] that covers all announcement dates in all 3 groups, with a buffer of (N*2 + 30) days on both sides.
    */
    void CalculateGlobalDateRange(const GroupManager& mgr, int N, 
                                  std::string& outStart, std::string& outEnd);
}




