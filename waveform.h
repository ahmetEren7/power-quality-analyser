// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : waveform.h - struct definition and analysis function declarations

#ifndef WAVEFORM_H
#define WAVEFORM_H

//--------------------------------structure---------------------------------------
typedef struct {
    double timestamp;     // for each samples time, starting at 0.0 to 0.0002s
    double voltageAphase; // phase A voltage (instantaneous voltage, nominally 230V RMS - theoretical peak 325.27V)
    double voltageBphase; // Phase B voltage, shifted 120 deg behind Phase A
    double voltageCphase; // Phase C voltage, shifted 240 deg behind Phase A
    double linecurrent;   // Line current magnitude, typically around 3.5 A
    double frequency;     // Instantaneous frequency estimate, nominally 50.0 Hz
    double powerfactor;   // Ratio of real to apparent power; a value of 0.95 is normal
    double thdpercent;    // Total Harmonic Distortion; the dataset contains values between 2.0 and 2.18 %
} WaveformSample;          // hold the all struct together

//--------------------------function declarations--------------------------------
// Calculation for RMS, Vpp, dc offset and clipping count for the chosen phase.
// RMS, Vpp, dc and clips are arrays of size 3 indexed by phase (A=0, B=1, C=2).
void analyse(double *RMS, double *Vpp, double *dc, int *clips,
             WaveformSample *data, int n, char phase);

#endif //WAVEFORM_H
