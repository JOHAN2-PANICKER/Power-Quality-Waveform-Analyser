//
// Created by johan on 27/03/2026.
/*Dynamic Memory Allocation - Allocate an array of WaveformSample using
 * malloc () sized to the number orf rows in the file, free all memory
 * before the program exists*/

#ifndef UNTITLED_CSVFILEREADER_H
#define UNTITLED_CSVFILEREADER_H
#include <stdio.h>
#include <stdlib.h>
#include "header.h"

//Create a function called loadCSV.
WaveformSample* loadCSV(const char*filename, int *count){
    FILE *fp = fopen(filename, "r"); // FILE=structure from 'stdlib.h',fp=pointer,fopen=command,"r"=read only.
    //Error message if file cannot be opened.
    if (fp== NULL){
        printf("Error opening file\n");
        return NULL;
    }

    char line[256]; // character array to store one line of data from the csv file.
    *count=0; // counter to count the number of rows in the csv file.

    fgets(line,sizeof(line),fp); //parse the header row.

    //Read through each line and count until you reach line with no data.
    while (fgets(line,sizeof(line),fp) !=NULL) {
        (*count)++;
}
    rewind(fp); /*rewinds pointer 'fp' back to start.
 * Alternatively can be achieved by open file again with new pointer.*/
    fgets(line,sizeof(line),fp); // skips header again.

    //Dynamic memory allocation
    WaveformSample*samples =malloc((*count)*sizeof(WaveformSample));

    //To close the file and release file resources to prevent resource leaks.
    if (samples==NULL){
        fclose(fp);
        return NULL;
    }

    //Pointer-based access - to use a pointer to traverse through each structure in the array.
    WaveformSample *ptr=samples;

    while (fgets(line, sizeof(line),fp) !=NULL){
        sscanf(line, "%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf",
               //Using the pointer-based access to populate the variables for each structure.
               &ptr->timestamp,
               &ptr->phase_A_voltage,
               &ptr->phase_B_voltage,
               &ptr->phase_C_voltage,
               &ptr->line_current,
               &ptr->frequency,
               &ptr->power_factor,
               &ptr->thd_percent);
        ptr++;
    }
    fclose(fp);
    return samples;
}
#endif //UNTITLED_CSVFILEREADER_H
