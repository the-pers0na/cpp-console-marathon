#include "sort.h"
#include <cstring>

int get_duration(marathon_result* item)
{
    int start_sec = item->start.hours * 3600 + item->start.minutes * 60 + item->start.seconds;
    int finish_sec = item->finish.hours * 3600 + item->finish.minutes * 60 + item->finish.seconds;
    return finish_sec - start_sec;
}

int compare_by_time(marathon_result* a, marathon_result* b)
{
    return get_duration(a) - get_duration(b);
}

int compare_by_club_and_name(marathon_result* a, marathon_result* b)
{
    int club_cmp = std::strcmp(a->club, b->club);
    if (club_cmp != 0)
    {
        return club_cmp;
    }
    return std::strcmp(a->participant.last_name, b->participant.last_name);
}

void bubble_sort(marathon_result* array[], int size, int (*compare)(marathon_result* a, marathon_result* b))
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (compare(array[j], array[j + 1]) > 0)
            {
                marathon_result* temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void quick_sort_rec(marathon_result* array[], int left, int right, int (*compare)(marathon_result* a, marathon_result* b))
{
    int i = left;
    int j = right;
    marathon_result* pivot = array[(left + right) / 2];

    while (i <= j)
    {
        while (compare(array[i], pivot) < 0) i++;
        while (compare(array[j], pivot) > 0) j--;
        if (i <= j)
        {
            marathon_result* temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }
    if (left < j) quick_sort_rec(array, left, j, compare);
    if (i < right) quick_sort_rec(array, i, right, compare);
}

void quick_sort(marathon_result* array[], int size, int (*compare)(marathon_result* a, marathon_result* b))
{
    if (size > 1)
    {
        quick_sort_rec(array, 0, size - 1, compare);
    }
}
