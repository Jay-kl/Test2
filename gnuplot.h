#pragma once

#include "Matrix.h"   // for Vector

namespace fre {

    // Plot expected CAAR for three groups (beat / meet / miss).
    // N is the event window half length (x from -N to +N).
    void plotCAARForThreeGroups(const Vector& beatCAAR,
                                const Vector& meetCAAR,
                                const Vector& missCAAR,
                                int N);

} 