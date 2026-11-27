#ifndef YEARDATA_H
#define YEARDATA_H

#include "mode.h"

#define SIZE 20
#define FIRST_YEAR 2005
#define LAST_YEAR 2024

typedef struct{
    int year;
    int totalAccidents;
    int uninjured;
    int killed;
    int seriouslyInjured;
    int slightlyInjured;
} YearStats;

int selectYear();
Mode getMode(char* mode);
void YEARDATAmenu(YearStats* stats);
YearStats* FillYearStats(char* filename);
void displayStat(YearStats* stats, int index);
void progressBar(float size);

#endif