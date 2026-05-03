// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : io.h - file I/O function declarations

#ifndef IO_H
#define IO_H

#include "waveform.h"

// Load the CSV file into the data array.
// Returns the number of samples read, or -1 if the file cannot be opened.
int loadCSV(const char *filename, WaveformSample *data, int max);

// Write the analysis results to a plain-text file.
// All metric arrays (RMS, Vpp, dc, clips, comp, phases) are size 3, indexed A=0, B=1, C=2.
// Returns 0 on success, -1 if the file cannot be opened for writing.
int writeResults(const char *filename, double *RMS, double *Vpp, double *dc,
                 int *clips, int *comp, char *phases);

#endif //IO_H
