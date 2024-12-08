#ifndef datetime_h
#define datetime_h

#include "boolean.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct{
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
}DateTime;

void createEmptyDateTime(DateTime *dt);

void setToCurrentTime(DateTime *dt);

boolean isEarlierThan(DateTime dt1, DateTime dt2);

void printDateTime(DateTime dt);

char *dateTimeToString(DateTime dt);

#endif