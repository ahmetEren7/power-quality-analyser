// lecture name : Programming for engineers
// student name : Eren SIK
// student id : 25026724
// Project name : power_quality_analyser
// File : waveform.h - struct definition

#ifndef WAVEFORM_H
#define WAVEFORM_H

//--------------------------------structure---------------------------------------
typedef struct {
    double timestamp;     // for each samples time, starting at 0.0 to 0.0002s
    double voltageAphase; // phase A voltage (nominally 230V RMS - peak 325.27V)
    double voltageBphase; // Phase B voltage, shifted 120 deg behind Phase A
    double voltageCphase; // Phase C voltage, shifted 240 deg behind Phase A
    double linecurrent;   // Line current magnitude, typically around 3.5 A
    double frequency;     // Instantaneous frequency estimate, nominally 50.0 Hz
    double powerfactor;   // Ratio of real to apparent power; nominally 0.95
    double thdpercent;    // Total Harmonic Distortion in percent
} WaveformSample;

#endif //WAVEFORM_H
