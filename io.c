// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : io.c - file I/O (load CSV)

#include <stdio.h>
#include "io.h"

int loadCSV(const char *filename, WaveformSample *data, int max) {

    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }

    char line[256];
    fgets(line, sizeof(line), file);          // skip header

    int n = 0;
    while (n < max && fscanf(file, "%lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf",
                  &(data + n)->timestamp,
                  &(data + n)->voltageAphase,
                  &(data + n)->voltageBphase,
                  &(data + n)->voltageCphase,
                  &(data + n)->linecurrent,
                  &(data + n)->frequency,
                  &(data + n)->powerfactor,
                  &(data + n)->thdpercent) == 8) {
        n = n + 1;
    }
    fclose(file);
    return n;
}
