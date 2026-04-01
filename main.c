/*Entry point only. Handles command-line arguments and
 * orchestrates function calls. Should not contain any analysis logic.*/
#include <stdio.h>
#include <stdlib.h>
#include "io.h"
#include "waveform.h"

#define DEBUG 1

int main(int argc,char *argv[]){
    //Check command-line argument.
    if (argc<2){
        printf("Usage: %s <csv_file>\n",argv[0]);
        return 0;
    }

    int count=0;
    //Call function 'loadCSV from 'IO.h'.
    WaveformSample*samples=loadCSV(argv[1],&count);
    //Check if loading of sampling failed.
    if (samples==NULL){
        printf("Failed to load CSV file in main 'loadCSV'.\n");
        return 2;
    }

    //Call function 'analyseWaveform' from 'waveform.h.
    WaveformReport report = analyseWaveform(samples,count);

    if (!writeResults("results.txt",&report)){
        printf("Failed to write results file in main.\n");
        free (samples);
        return 3;
    }

#if DEBUG
    if (!writeRawData ("raw_data.txt",samples,count)){
        printf("Failed to write raw debug file.\n");
    }
#endif

    //Free allocated memory.
    free(samples);
    return 0;
}