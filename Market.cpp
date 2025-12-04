/*
Edit history:

11-22-2025:
    Iris Liu: Implemented default constructor and getIWVreturn
*/

#include "Market.h"
#include <cmath>

namespace fre {
    Market::Market() {

        // Fill IWV
        const string api_token_file = "api_token.txt";
        const string url_common = "https://eodhistoricaldata.com/api/eod/";
        CurlAdjPrice(api_token_file, url_common, "2024-12-02", "2025-10-30", "IWV", IWV);

        // Fill dailyReturn
        for (int i = 0; i + 1 < IWV.size(); ++i) {
            if (IWV[i] <= 0) {
                dailyReturn.push_back(NAN);
            } else {
                dailyReturn.push_back(log(IWV[i + 1] / IWV[i]));
            }
        }

    }

    // Returns sliced dailyReturn for event window [-N, N]
    Vector Market::getIWVreturn(int idx, int N) {
        Vector IWVWindow;
        const int size = (int)dailyReturn.size();
        if (size == 0) {
            throw runtime_error("IWV data is empty");
        }

        const int startIdx = idx - N - 1;
        const int windowSize = 2 * N + 1;
        const int endIdx = startIdx + windowSize - 1;
        if (startIdx < 0 || endIdx >= size) {
            throw out_of_range("Requested IWV slice exceeds available range");
        }

        IWVWindow.resize(windowSize);
        Vector::iterator startIt = dailyReturn.begin() + startIdx;
        copy(startIt, startIt + windowSize, IWVWindow.begin());

        // Test code

        // cout << "Rmt: " << endl;
        // cout << IWVWindow;
        // cout << "Rmt size: " << IWVWindow.size() << endl;

        return IWVWindow;
    }
}
