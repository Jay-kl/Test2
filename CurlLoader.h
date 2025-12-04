/*
Edit history:

11-21-2025:
    Charon Tang: ...
11-22-2025:
    Iris Liu: Made changes to CurlAdjPrice and GetStartEndDate 
              for the purpose of retrieving IWV price and get the correct range of IWV price to be used 
*/

#pragma once
#include <cstddef>   // for size_t
#include <string>    // for std::string
#include <vector>
#include "Stock.h"


using namespace std;

namespace fre {

    struct MemoryStruct {
        char* memory;
        size_t size;
    };

    void* myrealloc(void* ptr, size_t size);
    int write_data2(void* ptr, size_t size, size_t nmemb, void* data);
    string read_api_token(const string& filename);
    void CurlAdjPrice(const string api_token_file, string url_common, string start_date, string end_date, string symbol, Vector& AdjVector);
    void allbusinessdate(vector<string>& AllBusinessDate);
    void alldate(vector<string>& AllDate);
    int GetStartEndDate(const vector<string>& AllBusinessDate, const vector<string>& AllDate, vector<string>& StartEndDate, Stock * stock, int N);

}