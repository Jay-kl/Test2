/*
Edit history:

11-22-2025:
    Iris Liu: Created Market class with private fields IWV (IWV prices) and dailyReturn
              Created default constructor and getIWVreturn
*/
#pragma once

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "CurlLoader.h"
#include "Matrix.h"

using namespace std;

namespace fre {
    class Market {
    private:
        Vector IWV;
        Vector dailyReturn;
    public:
        Market();
        Vector getIWVreturn(int idx, int N);
    };
}
