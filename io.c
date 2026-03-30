//
// Created by johan on 27/03/2026.
/*File I/O to load data - Open the CSV, parse the header row, reach each
 * data row into your struct array, and handle file-not-found errors gracefully.*/

#include <stdio.h>
#include <stdlib.h>
#include "WaveformSampleStuct.h"
#include "io.h"
#include "waveform.h"
// Create Function to count the number of rows in the CSV file.
static int countRows(const char*filename) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("countRows:Failed to open %s\n", filename);
        return -1;
    }
    char line[256];
    int count = 0;

    fgets(line, sizeof(line), fp);//skips header.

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
    WaveformSample*samples=malloc((*count)*sizeof(WaveformSample));
    if (samples==NULL){
        printf("Memory allocation failed.\n");
        return NULL;

    }
    //Open file again to read data.
    FILE*fp=fopen(filename,"r");
    if (fp==NULL){
        printf("loadCSV: Failed to open %s\n",filename);
        free(samples);
        return NULL;
    }
    char line[256];
    fgets(line,sizeof(line),fp);//Skips header row.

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
    fprintf(fp,"Phase A: %.2f V\n", report->rmsA);
    fprintf(fp,"Phase B: %.2f V\n", report->rmsB);
    fprintf(fp,"Phase C: %.2f V\n", report->rmsC);

    fprintf(fp,"\nPeak-to-Peak Voltage:\n");
    fprintf(fp,"Phase A: %.2f V\n", report->p2pA);
    fprintf(fp,"Phase B: %.2f V\n", report->p2pB);
    fprintf(fp,"Phase C: %.2f V\n", report->p2pC);

    fprintf(fp,"\nDC Offset:\n");
    fprintf(fp,"Phase A: %.2f V\n", report->dcA);
    fprintf(fp,"Phase B: %.2f V\n", report->dcB);
    fprintf(fp,"Phase C: %.2f V\n", report->dcC);

    fprintf(fp, "\nClipping Detected:\n");
    fprintf(fp, "Phase A: %s\n",report->clipA ? "YES" : "NO");
    fprintf(fp, "Phase B: %s\n",report->clipB ? "YES" : "NO");
    fprintf(fp, "Phase C: %s\n",report->clipC ? "YES" : "NO");

    fprintf(fp, "\nCompliance (+/-10%% of 230V):\n");
    fprintf(fp, "Phase A: %s\n", report->compliantA ? "PASS" : "FAIL");
    fprintf(fp, "Phase B: %s\n", report->compliantB ? "PASS" : "FAIL");
    fprintf(fp, "Phase C: %s\n", report->compliantC ? "PASS" : "FAIL");
    fclose(fp);
    return 1;
}

