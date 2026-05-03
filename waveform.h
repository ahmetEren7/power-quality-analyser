// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : waveform.h - struct definition and analysis function declarations

#ifndef WAVEFORM_H
#define WAVEFORM_H

//--------------------------------structure---------------------------------------
typedef struct {
    double timestamp;
    double voltageAphase;
    double voltageBphase;
    double voltageCphase;
    double linecurrent;
    double frequency;
    double powerfactor;
    double thdpercent;
} WaveformSample;

//--------------------------function declarations--------------------------------
// Compute RMS, Vpp, dc offset and clipping count for the given phase.
void analyse(double *RMS, double *Vpp, double *dc, int *clips,
             WaveformSample *data, int n, char phase);

#endif //WAVEFORM_H
