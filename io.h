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

#endif //IO_H
