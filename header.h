//
// Created by johan on 27/03/2026.
//
/*Define a WaveformSample struct - create a header file (.h) that holds all
 * 8 fields for a single row of the CSV.*/
#ifndef UNTITLED_HEADER_H
#define UNTITLED_HEADER_H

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
// Function prototype
WaveformSample* loadCSV(const char* filename,int *count);
#endif //UNTITLED_HEADER_H
