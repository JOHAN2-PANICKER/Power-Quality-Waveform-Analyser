//
// Created by johan on 27/03/2026.
//
/*Define a WaveformSample struct - create a header file (.h) that holds all
 * 8 fields for a single row of the CSV.*/
#ifndef UNTITLED_WAVEFORMSAMPLESTUCT_H
#define UNTITLED_WAVEFORMSAMPLESTUCT_H

typedef struct{
    double timestamp;
    double phase_A_voltage;
    double phase_B_voltage;
    double phase_C_voltage;
    double line_current;
    double frequency;
    double power_factor;
    double thd_percent;
}WaveformSample;

#endif //UNTITLED_WAVEFORMSAMPLESTUCT_H
