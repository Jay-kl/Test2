
#include "gnuplot.h"
#include "Matrix.h"

#include <cstdio>   // for FILE, fopen, fprintf, etc.
#include <vector>

namespace fre {

    void plotCAARForThreeGroups(const Vector& beatCAAR,
                                const Vector& meetCAAR,
                                const Vector& missCAAR,
                                int N) {
        // 1) Basic checks
        int length = beatCAAR.size();
        if (length == 0) {
            printf("No CAAR data to plot.\n");
            return;
        }

        // Make sure all three groups have data.
        int lengthMeet = meetCAAR.size();
        int lengthMiss = missCAAR.size();

        // Use the smallest length among the three, to be safe.
        if (lengthMeet < length) {
            length = lengthMeet;
        }
        if (lengthMiss < length) {
            length = lengthMiss;
        }

        if (length == 0) {
            printf("CAAR vectors have zero length.\n");
            return;
        }

        // 2) Prepare x axis: event day from -N to +N.
        // ???  check !!!!If length != 2N+1, we still just fill 0..length-1 with -N..( -N + length - 1 ).
        std::vector<double> xData(length);
        for (int i = 0; i < length; i++) {
            xData[i] = i - N;  // day index
        }

        // 3) Temp file names for gnuplot
        const char* tempDataFileName1 = "tempData1";
        const char* tempDataFileName2 = "tempData2";
        const char* tempDataFileName3 = "tempData3";

        FILE* gnuplotPipe;
        FILE* tempDataFile;
        double x, y;
        int i;

        const char* title = "Expected CAAR for Three Groups";
        const char* yLabel = "CAAR";

        // 4) Open gnuplot
        gnuplotPipe = popen("gnuplot -persist", "w");

        if (gnuplotPipe) {
            // Basic settings
            fprintf(gnuplotPipe, "set grid\n");
            fprintf(gnuplotPipe, "set title '%s'\n", title);
            // vertical line at event day 0
            fprintf(gnuplotPipe,
                    "set arrow from 0,graph(0,0) to 0,graph(1,1) nohead lc rgb 'red'\n");
            fprintf(gnuplotPipe,
                    "set xlabel 'Event Day (0 = Announcement)'\nset ylabel '%s'\n",
                    yLabel);

            // Tell gnuplot to plot three data files as three lines
            fprintf(gnuplotPipe,
                    "plot \"%s\" with lines title 'Beat', "
                    "\"%s\" with lines title 'Meet', "
                    "\"%s\" with lines title 'Miss'\n",
                    tempDataFileName1,
                    tempDataFileName2,
                    tempDataFileName3);
            fflush(gnuplotPipe);

            // 5) Write data for beat group
            tempDataFile = fopen(tempDataFileName1, "w");
            for (i = 0; i < length; i++) {
                x = xData[i];
                y = beatCAAR[i];
                fprintf(tempDataFile, "%lf %lf\n", x, y);
            }
            fclose(tempDataFile);

            // 6) Write data for meet group
            tempDataFile = fopen(tempDataFileName2, "w");
            for (i = 0; i < length; i++) {
                x = xData[i];
                y = meetCAAR[i];
                fprintf(tempDataFile, "%lf %lf\n", x, y);
            }
            fclose(tempDataFile);

            // 7) Write data for miss group
            tempDataFile = fopen(tempDataFileName3, "w");
            for (i = 0; i < length; i++) {
                x = xData[i];
                y = missCAAR[i];
                fprintf(tempDataFile, "%lf %lf\n", x, y);
            }
            fclose(tempDataFile);

            // 8) Wait for user, then clean up
            printf("press enter to continue...");
            getchar();

            remove(tempDataFileName1);
            remove(tempDataFileName2);
            remove(tempDataFileName3);

            fprintf(gnuplotPipe, "exit\n");
            pclose(gnuplotPipe);
        } else {
            printf("gnuplot not found...\n");
        }
    }

} 