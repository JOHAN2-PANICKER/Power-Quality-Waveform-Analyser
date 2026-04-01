//
// Created by johan on 27/03/2026.

#ifndef UNTITLED_IO_H
#define UNTITLED_IO_H

#include "WaveformSampleStuct.h"
#include "waveform.h"

WaveformSample*loadCSV(const char*filename, int *count);
int writeResults(const char *filename, const WaveformReport *report);
int writeRawData(const char *filename, const WaveformSample *samples, int count);


#endif //UNTITLED_IO_H
