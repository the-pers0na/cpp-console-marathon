#ifndef MARATHON_H
#define MARATHON_H

#include "constants.h"

struct time_value
{
    int hours;
    int minutes;
    int seconds;
};

struct person
{
    char last_name[MAX_STRING_SIZE];
    char first_name[MAX_STRING_SIZE];
    char middle_name[MAX_STRING_SIZE];
};

struct marathon_result
{
    int number;
    person participant;
    time_value start;
    time_value finish;
    char club[MAX_STRING_SIZE];
};

#endif