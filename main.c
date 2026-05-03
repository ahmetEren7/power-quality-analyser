// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : main.c - entry point only (CLI args + orchestration, no analysis logic)

#include <stdio.h>
#include <stdlib.h>
#include "waveform.h"
#include "io.h"

#define MAX_SAMPLES 1000

//---------------------------main program--------------------------------------
int main(int argc, char *argv[]) {

    // accept a filename as a command-line argument; fall back to default name
    const char *inputFile  = (argc > 1) ? argv[1] : "power_quality_log.csv";
    const char *outputFile = "results.txt";

    WaveformSample *data = malloc(MAX_SAMPLES * sizeof(WaveformSample)); // allocate memory for data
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

    double RMS[3] = {0}, Vpp[3] = {0}, dc[3] = {0};
    int clips[3] = {0};                                     // per-phase clip count
    int comp[3];
    char phases[3] = {'A', 'B', 'C'};

    for (int i = 0; i < 3; i++) {
        analyse(RMS, Vpp, dc, clips, data, n, phases[i]);
        comp[i] = (RMS[i] >= 207 && RMS[i] <= 253);
    }

    printf("power_quality_analyser\n");                     // display the results from analyses

    for (int i = 0; i < 3; i++) {                           // analyse for the all phase ('A', 'B', 'C')
        printf("\nphase %c\n", phases[i]);

        printf("RMS = %.2f V\n", RMS[i]);
        printf("Vpp = %.2f V\n", Vpp[i]);
        printf("dc = %.2f V\n",  dc[i]);
        printf("clip = %d\n",    clips[i]);

        if (comp[i]) {
            printf("status = OK\n");
        } else {
            printf("status = NOT OK\n");
        }
    }

    if (writeResults(outputFile, RMS, Vpp, dc, clips, comp, phases) != 0) {
        printf("error writing file\n");
        free(data);
        return 1;
    }

    free(data);                                             // free allocated memory
    return 0;
}
