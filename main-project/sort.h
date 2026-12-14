#ifndef SORT_H
#define SORT_H

#include "marathon.h"

void bubble_sort(marathon_result* array[], int size, int (*compare)(marathon_result* a, marathon_result* b));
void quick_sort(marathon_result* array[], int size, int (*compare)(marathon_result* a, marathon_result* b));

int compare_by_time(marathon_result* a, marathon_result* b);
int compare_by_club_and_name(marathon_result* a, marathon_result* b);

#endif
