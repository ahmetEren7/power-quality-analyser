// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : io.h - file I/O function declarations

#ifndef IO_H
#define IO_H

#include "waveform.h"

int loadCSV(const char *filename, WaveformSample *data, int max);

int writeResults(const char *filename, double *RMS, double *Vpp, double *dc,
                 int clips, int *comp, char *phases);

#endif //IO_H
