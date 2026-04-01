//
// Created by johan on 27/03/2026.
/*File I/O to load data - Open the CSV, parse the header row, reach each
 * data row into your struct array, and handle file-not-found errors gracefully.*/

#include <stdio.h>
#include <stdlib.h>
#include "io.h"

// Create Function to count the number of rows in the CSV file.
static int countRows(const char*filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("countRows: failed to open %s\n", filename);
        return -1;
    }
    char line[256];
    int count = 0;

    if (fgets(line, sizeof(line), fp) == NULL){
        fclose(fp);
        return 0;
    }//skips header if .

    //While loop to count rows until empty.
    while (fgets(line, sizeof(line), fp) != NULL) {
        count++;
    }
    fclose(fp);
    return count;
}

//
WaveformSample*loadCSV(const char *filename,int*count){
    //Acquire the row count from countRows function.
    *count=countRows(filename);
    if (*count<=0){
        return NULL;
    }
    // Allocate memory using malloc.
    WaveformSample*samples=malloc((size_t)(*count)*sizeof(WaveformSample));
    if (samples==NULL){
        printf("loadCSV: memory allocation failed.\n");
        return NULL;

    }
    //Open file again to read data.
    FILE*fp=fopen(filename,"r");
    if (fp==NULL){
        printf("loadCSV: failed to open %s\n",filename);
        free(samples);
        return NULL;
    }
    char line[256]; //array to capture row data in csv file.
    if (fgets(line,sizeof(line),fp) == NULL) {//Skips header row.
        fclose(fp);
        free(samples);
        return NULL;
    }

    //Pointer-based data access - Use pointer arithmatic or pointer parameters to pass and modify the data.
    WaveformSample *ptr=samples;
    while (fgets(line, sizeof(line),fp) !=NULL){
        if(sscanf(line, "%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf",
                //Using the pointer-based access to populate the variables for each structure.
               &ptr->timestamp,
               &ptr->phase_A_voltage,
               &ptr->phase_B_voltage,
               &ptr->phase_C_voltage,
               &ptr->line_current,
               &ptr->frequency,
               &ptr->power_factor,
               &ptr->thd_percent)==8)
        ptr++;
    }
    fclose(fp);
    return samples;/*output of this function is to return populated array of samples
 * using WaveformSample struct.*/
}

// Create "writeResults" function to record waveform results into results.txt.
int writeResults(const char*filename, const WaveformReport *report){
    FILE *fp =fopen(filename,"w");
    if (fp==NULL){
        return 0;
    }

    fprintf(fp,"Power Quality Analysis Results\n");
    fprintf(fp,"------------------------------\n");

    fprintf(fp,"RMS Voltage:\n");
    fprintf(fp,"Phase A: %.2f V\nPhase B: %.2f V\nPhase C: %.2f V\n",
    report->rmsA,report->rmsB,report->rmsC);

    fprintf(fp,"\nPeak-to-Peak Voltage:\n");
    fprintf(fp,"Phase A: %.2f V\nPhase B: %.2f V\nPhase C: %.2f V\n",
    report->p2pA, report->p2pB, report->p2pC);

    fprintf(fp,"\nDC Offset:\n");
    fprintf(fp,"Phase A: %.2f V\nPhase B: %.2f V\nPhase C: %.2f V\n",
    report->dcA, report->dcB, report->dcC);

    fprintf(fp, "\nClipping Detected:\n");
    fprintf(fp, "Phase A: %s\nPhase B: %s\nPhase C: %s\n",
    report->clipA ? "YES" : "NO",
    report->clipB ? "YES" : "NO",
    report ->clipC ? "YES" : "NO");

    fprintf(fp, "\nCompliance (+/-10%% of 230V):\n");
    fprintf(fp, "Phase A: %s\nPhase B: %s\nPhase C: %s\n",
    report->compliantA ? "PASS" : "FAIL",
    report->compliantB ? "PASS" : "FAIL",
    report->compliantC ? "PASS" : "FAIL");

    fclose(fp);
    return 1;
}

//Create function 'writeRawData' as debug output to ensure data from csv is being captured by the program.
int writeRawData (const char *filename, const WaveformSample *samples, int count){
    FILE*fp=fopen(filename,"w");
    if (fp==NULL){
        printf("writeRawData: failed to open %s.\n",filename);
        return 0;
    }

    fprintf(fp,"TIMESTAMP,A,B,C,CURRENT,FREQ,PF,THD\n");

    //Pointer-based access.
    const WaveformSample *ptr=samples;
    for (int i=0; i<count; i++){
        fprintf(fp,"%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf\n",
                //Using the pointer-based access to populate the variables for each structure.
                  ptr->timestamp,
                  ptr->phase_A_voltage,
                  ptr->phase_B_voltage,
                  ptr->phase_C_voltage,
                  ptr->line_current,
                  ptr->frequency,
                  ptr->power_factor,
                  ptr->thd_percent);
            ptr++; //move to next struct.

    }
    fclose(fp);
    return 1;
}

