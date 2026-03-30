//
// Created by johan on 28/03/2026.
//

#ifndef UNTITLED_WAVEFORM_H
#define UNTITLED_WAVEFORM_H
#include "WaveformSampleStuct.h"
//Structure for Waveform Report.
typedef struct {
    double rmsA, rmsB, rmsC;
    double p2pA, p2pB, p2pC;
    double dcA, dcB, dcC;
    int clipA, clipB, clipC;
    int compliantA, compliantB, compliantC;
}WaveformReport;

WaveformReport analyseWaveform(const WaveformSample *samples, int count);
#endif //UNTITLED_WAVEFORM_H
