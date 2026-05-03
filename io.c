// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : io.c - file I/O (load CSV, write results)

#include <stdio.h>
#include "io.h"

int loadCSV(const char *filename, WaveformSample *data, int max) {

    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }

    char line[256];
    fgets(line, sizeof(line), file);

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

int writeResults(const char *filename, double *RMS, double *Vpp, double *dc,
                 int clips, int *comp, char *phases) {

    FILE *out = fopen(filename, "w");
    if (out == NULL) {
        return -1;
    }

    fprintf(out, "power_quality_analyser\n");

    for (int i = 0; i < 3; i++) {
        fprintf(out, "\nphase %c\n", phases[i]);
        fprintf(out, "RMS = %.2f V\n", RMS[i]);
        fprintf(out, "Vpp = %.2f V\n", Vpp[i]);
        fprintf(out, "dc = %.2f V\n",  dc[i]);
        fprintf(out, "number of clips = %d\n", clips);
        if (comp[i]) {
            fprintf(out, "status = OK\n");
        } else {
            fprintf(out, "status = NOT OK\n");
        }
    }

    fclose(out);
    return 0;
}
