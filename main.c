// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : main.c - entry point

#include <stdio.h>
#include <stdlib.h>
#include "waveform.h"
#include "io.h"

#define MAX_SAMPLES 1000

int main(int argc, char *argv[]) {

    const char *inputFile = (argc > 1) ? argv[1] : "power_quality_log.csv";

    WaveformSample *data = malloc(MAX_SAMPLES * sizeof(WaveformSample));
    if (!data) {
        printf("memory error\n");
        return 1;
    }

    int n = loadCSV(inputFile, data, MAX_SAMPLES);
    if (n < 0) {
        printf("Error opening file\n");
        free(data);
        return 1;
    }

    printf("power_quality_analyser\n");
    printf("Loaded %d samples from %s\n", n, inputFile);

    free(data);
    return 0;
}
