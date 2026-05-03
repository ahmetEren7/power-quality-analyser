// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : waveform.c - analysis functions (RMS, Vpp, DC offset, clipping)

#include <math.h>
#include "waveform.h"

//--------------------------function analyses-------------------------------------
void analyse(double *RMS, double *Vpp, double *dc, int *clips,   // calculation for RMS, Vpp, dc offset and clipping count
             WaveformSample *data, int n, char phase) {

    double sumSquares = 0; // for rms calculation
    double total = 0;      // for dc offset calculation
    double maxVal, minVal;
    double value;
    int idx;               // 0 = phase A, 1 = phase B, 2 = phase C

    if (n <= 0) return;

    // pick the index slot for this phase
    if (phase == 'A') {
        idx = 0;
    } else if (phase == 'B') {
        idx = 1;
    } else {
        idx = 2;
    }

    // initialise min/max with the first sample of the chosen phase
    if (phase == 'A') {
        value = data[0].voltageAphase;
    } else if (phase == 'B') {
        value = data[0].voltageBphase;
    } else {
        value = data[0].voltageCphase;
    }
    maxVal = value;
    minVal = value;

    for (int i = 0; i < n; i = i + 1) {       // loop through for samples

        if (phase == 'A') {
            value = data[i].voltageAphase;    // get current sample voltage
        } else if (phase == 'B') {
            value = data[i].voltageBphase;
        } else {
            value = data[i].voltageCphase;
        }

        sumSquares += value * value;          // calculation for rms
        total += value;                       // for dc offset value

        if (value > maxVal) {                 // for find maximum waveform value
            maxVal = value;
        }
        if (value < minVal) {                 // for find minimum waveform value
            minVal = value;
        }

        if (fabs(value) >= 324.9) {           // check for clipping (sensor hard limit per brief)
            clips[idx] += 1;
        }
    }

    RMS[idx] = sqrt(sumSquares / n);          // root mean square voltage
    Vpp[idx] = maxVal - minVal;               // peak to peak voltage
    dc[idx]  = total / n;                     // dc offset
}
