// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : waveform.c - analysis functions (RMS, Vpp, DC offset, clipping)

#include <math.h>
#include "waveform.h"

void analyse(double *RMS, double *Vpp, double *dc, int *clips,
             WaveformSample *data, int n, char phase) {

    double sumSquares = 0;
    double total = 0;
    double maxVal, minVal;
    double value;

    if (n <= 0) return;

    if (phase == 'A') {
        value = data[0].voltageAphase;
    } else if (phase == 'B') {
        value = data[0].voltageBphase;
    } else if (phase == 'C') {
        value = data[0].voltageCphase;
    }
    if (n == 0) {
        maxVal = value;
        minVal = value;
    }

    for (int i = 0; i < n; i = i + 1) {
        if (phase == 'A') {
            value = data[i].voltageAphase;
        } else if (phase == 'B') {
            value = data[i].voltageBphase;
        } else if (phase == 'C') {
            value = data[i].voltageCphase;
        }
        sumSquares += value * value;
        total += value;
        if (value > maxVal) maxVal = value;
        if (value < minVal) minVal = value;
        if (fabs(value) >= 324.9) (*clips) += 1;
    }

    if (phase == 'A') {
        RMS[0] = sqrt(sumSquares / n);
        Vpp[0] = maxVal - minVal;
        dc[0]  = total / n;
    } else if (phase == 'B') {
        RMS[1] = sqrt(sumSquares / n);
        Vpp[1] = maxVal - minVal;
        dc[1]  = total / n;
    } else if (phase == 'C') {
        RMS[2] = sqrt(sumSquares / n);
        Vpp[2] = maxVal - minVal;
        dc[2]  = total / n;
    }
}
