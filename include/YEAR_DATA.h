#ifndef YEARDATA_H
#define YEARDATA_H

#define SIZE 20
#define FIRST_YEAR 2005
#define LAST_YEAR 2024



typedef struct{
    int year;
    int totalAccidents;
    int uninjured;
    int killed;
    int seriouslyInjured;
    int sightlyInjured;
} YearStats;

typedef enum{
    INVALIDE_MODE = -1,
    YEAR_DATA,
    AGE_DATA,
    CRASH_DATA
} Mode;



int selectYear();
Mode getMode(char* mode);
int YEARDATAmenu();
YearStats* FillYearStats(char* file);
void displayStat(YearStats* tab, int indice);

#endif