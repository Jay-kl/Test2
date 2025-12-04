/*
Edit history:

11-21-2025:
    Charon Tang: ...
11-22-2025:
    Iris Liu: Made changes to CurlAdjPrice and GetStartEndDate 
              for the purpose of retrieving IWV price and get the correct range of IWV price to be used 
*/

#include <cstring>
#include <iostream>  
#include <vector>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <mutex>
#include <stdexcept>
#include <cstdlib>
#include "CurlLoader.h"
#include "curl/curl.h"
#include "Stock.h"



using namespace std;

namespace {
    std::once_flag curlInitFlag;
    void ensureCurlGlobalInit() {
        std::call_once(curlInitFlag, []() {
            if (curl_global_init(CURL_GLOBAL_ALL) != 0) {
                throw std::runtime_error("curl_global_init failed");
            }
            std::atexit([]() {
                curl_global_cleanup();
            });
        });
    }
}

namespace fre {


    void* myrealloc(void* ptr, size_t size)
    {
        if (ptr)
            return realloc(ptr, size);
        else
            return malloc(size);
    }

    int write_data2(void* ptr, size_t size, size_t nmemb, void* data)
    {
        size_t realsize = size * nmemb;
        struct MemoryStruct* mem = (struct MemoryStruct*)data;
        mem->memory = (char*)myrealloc(mem->memory, mem->size + realsize + 1);
        if (mem->memory) {
            memcpy(&(mem->memory[mem->size]), ptr, realsize);
            mem->size += realsize;
            mem->memory[mem->size] = 0;
        }
        return realsize;
    }

    // Helper function to read API token from a file
    string read_api_token(const string& filename) {
        ifstream fin(filename);
        string token;
        if (fin.is_open()) {
            getline(fin, token);
            fin.close();
        } else {
            throw runtime_error("Failed to open API token file: " + filename);
        }
        return token;
    }

    void allbusinessdate(vector<string>& AllBusinessDate) {
        ifstream fin("Businessdate.txt");
        if (!fin.is_open()) {
            cerr << "Failed to open Date.txt" << endl;
            return;
        }

        string line;
        while (getline(fin, line)) {
            size_t pos = line.find_first_of(',');
            string sDate;
            sDate = line.substr(0, pos);
            AllBusinessDate.push_back(sDate);
        }

        fin.close(); 
    }

    void alldate(vector<string>& AllDate){
        ifstream fin("Date.txt");
        if (!fin.is_open()) {
            cerr << "Failed to open Date.txt" << endl;
            return;
        }
        string line;
        while (getline(fin, line)) {
            AllDate.push_back(line);
        }
        fin.close(); 
    }

    int GetStartEndDate(const vector<string>& AllBusinessDate, const vector<string>& AllDate, vector<string>& StartEndDate, Stock * stock, int N){
        StartEndDate.resize(2);
        string AnnounceDate = stock->getannounceDate();
        auto it = find(AllBusinessDate.begin(), AllBusinessDate.end(), AnnounceDate);

        int idx;
        if (it != AllBusinessDate.end()) {
            // get the index and find start and end
            idx = it - AllBusinessDate.begin();
        } else {
            // not in bussiness date
            // 不是交易日 → 找最近的 business date
            // 先在 AllDate 找其位置
            auto it2 = find(AllDate.begin(), AllDate.end(), AnnounceDate);
            if (it2 == AllDate.end()) {
                throw runtime_error("AnnounceDate not found in AllDate!");
            }

            int all_idx = it2 - AllDate.begin();

            // after business date
            idx = -1;
            for (int i = all_idx; i < (int)AllDate.size(); ++i) {
                auto it3 = find(AllBusinessDate.begin(), AllBusinessDate.end(), AllDate[i]);
                if (it3 != AllBusinessDate.end()) {
                    idx = it3 - AllBusinessDate.begin();
                    break;
                }
            }
            if (idx == -1){
                throw runtime_error("AnnounceDate not found in AllDate for near point!");
            }
            
        }
        int startIdx = idx - N - 1;
        int endIdx   = idx + N;
        if (startIdx < 0 || endIdx >= (int)AllBusinessDate.size()) {
            return -1;
        }

        StartEndDate[0] = AllBusinessDate[startIdx];
        StartEndDate[1] = AllBusinessDate[endIdx];

        stock->setIdx(idx);
        return idx;
                
    }
            

    void CurlAdjPrice(const string api_token_file, string url_common, string start_date, string end_date, string symbol, Vector& AdjVector)
    {
        try {
            ensureCurlGlobalInit();

            string api_token = read_api_token(api_token_file);

            CURL* handle;
            CURLcode status;

            handle = curl_easy_init();

            if (!handle) {
                throw runtime_error("Curl init failed!");
            }

            //string url_common = "https://eodhistoricaldata.com/api/eod/";
            //string start_date = "2025-11-01";
            //string end_date = "2025-11-31";

            struct MemoryStruct data;
            data.memory = NULL;
            data.size = 0;
            

            string url_request = url_common + symbol + ".US?" + "from=" + start_date + "&to=" + end_date + "&api_token=" + api_token + "&period=d";
            curl_easy_setopt(handle, CURLOPT_URL, url_request.c_str());

            curl_easy_setopt(handle, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:74.0) Gecko/20100101 Firefox/74.0");
            curl_easy_setopt(handle, CURLOPT_SSL_VERIFYPEER, 0);
            curl_easy_setopt(handle, CURLOPT_SSL_VERIFYHOST, 0);




            curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, write_data2);
            curl_easy_setopt(handle, CURLOPT_WRITEDATA, (void*)&data);

            status = curl_easy_perform(handle);

            if (status != CURLE_OK) {
                free(data.memory);
                throw runtime_error(string("curl_easy_perform() failed: ") + curl_easy_strerror(status));
            }
            stringstream sData;
            sData.str(data.memory);
            string sValue;
            double dAdjClose = 0;
            string line;

            while (getline(sData, line)) {
                size_t found = line.find('-');
                if (found != std::string::npos)
                {
                    //cout << line << endl;
                    line.erase(line.find_last_of(','));
                    sValue = line.substr(line.find_last_of(',') + 1);
                    dAdjClose = strtod(sValue.c_str(), NULL);
                    AdjVector.push_back(dAdjClose);
                    // open it when need print
                    //cout << std::fixed << ::setprecision(2) << dAdjClose << endl;

                //    cout << line.substr(0, line.find(',')) << endl;

                }
            }
            // copy the data
            // stock.setadjClosePrices(AdjVector);
            free(data.memory);
            
            curl_easy_cleanup(handle);

        }
        catch (const exception& ex) {
            cerr << "Exception: " << ex.what() << endl;
        }
        catch (...) {
            cerr << "Unknown exception occurred." << endl;
        }

    }
}