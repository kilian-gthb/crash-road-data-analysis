#ifndef MODE_H
#define MODE_H

typedef enum{
    INVALIDE_MODE = -1,
    YEAR_DATA,
    AGE_DATA,
    CRASH_DATA
} Mode;

Mode getMode(char* mode);

#endif