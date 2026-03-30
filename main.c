/*Entry point only. Handles command-line arguments and
 * orchestrates function calls. Should not contain any analysis logic.*/
#include <stdio.h>
#include <stdlib.h>
#include "io.h"
#include "waveform.h"
#define DEBUG 0
int main(int argc,char *argv[]){
    //Check command-line argument.
    if (argc<2){
        printf("Usage: %s <csv_file>\n",argv[0]);
        return 1;
    }

    int count=0;
    //Call function 'loadCSV from 'IO.h' (this internally calls DMA).
    WaveformSample*samples=loadCSV(argv[1],&count);
    //Check if loading of sampling failed.
    if (samples==NULL){
        printf("Failed to load CSV file.\n");
        return 2;
    }

    WaveformReport report = analyseWaveform(samples,count);

    if (!writeResults("results.txt",&report)){
        printf("Failed to write results file.\n");
    }
#if DEBUG
    printf("total samples loaded: %d\n",count);


    WaveformSample*ptr=samples;

    for (int i=0;i<count;i++) {
        printf("Sample %d:\n", i + 1);
        printf("Timestamp: %lf\n", ptr->timestamp);
        printf("Phase A Voltage: %lf\n", ptr->phase_A_voltage);
        printf("Phase B Voltage: %lf\n", ptr->phase_B_voltage);
        printf("Phase C Voltage: %lf\n", ptr->phase_C_voltage);
        printf("Line Current: %lf\n", ptr->line_current);
        printf("Frequency: %lf\n", ptr->frequency);
        printf("Power Factor: %lf\n", ptr->power_factor);
        printf("THD Percent: %lf\n", ptr->thd_percent);
        printf("----------------------\n");
        ptr++;
    }
#endif

    //Free allocated memory.
    free(samples);

    return 0;
}