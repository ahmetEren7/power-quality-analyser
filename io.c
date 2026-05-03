// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : io.c - file I/O (load CSV, write results)

#include <stdio.h>
#include "io.h"

//--------------------------load CSV----------------------------------------------
int loadCSV(const char *filename, WaveformSample *data, int max) {

    FILE *file = fopen(filename, "r");        // open for CSV file to read
    if (!file) {
        return -1;                            // file cannot be opened
    }

    char line[256];
    fgets(line, sizeof(line), file);          // skip header CSV

    int n = 0;

    while (n < max && fscanf(file, "%lf, %lf, %lf, %lf, %lf, %lf, %lf, %lf",
                  &(data + n)->timestamp,
                  &(data + n)->voltageAphase,
                  &(data + n)->voltageBphase,
                  &(data + n)->voltageCphase,
                  &(data + n)->linecurrent,
                  &(data + n)->frequency,
                  &(data + n)->powerfactor,
                  &(data + n)->thdpercent) == 8) {   // read the data for 8 fields (struct)
        n = n + 1;                            // count the samples
    }
    fclose(file);
    return n;
}

//--------------------------write results-----------------------------------------
int writeResults(const char *filename, double *RMS, double *Vpp, double *dc,
                 int *clips, int *comp, char *phases) {

    FILE *out = fopen(filename, "w");         // create a file for results (output)

    if (out == NULL) {
        return -1;
    }

    fprintf(out, "power_quality_analyser\n");

    for (int i = 0; i < 3; i++) {
        fprintf(out, "\nphase %c\n", phases[i]);   // writes the results (outputs)

        fprintf(out, "RMS = %.2f V\n", RMS[i]);
        fprintf(out, "Vpp = %.2f V\n", Vpp[i]);
        fprintf(out, "dc = %.2f V\n",  dc[i]);
        fprintf(out, "number of clips = %d\n", clips[i]);

        if (comp[i]) {
            fprintf(out, "status = OK\n");
        } else {
            fprintf(out, "status = NOT OK\n");
        }
    }

    fclose(out);
    return 0;
}
