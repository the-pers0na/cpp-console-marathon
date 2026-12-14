#include "processing.h"

time_value process(marathon_result* array[], int size)
{
    int min_seconds = (array[0]->finish.hours * 3600 + array[0]->finish.minutes * 60 + array[0]->finish.seconds) -
                      (array[0]->start.hours * 3600 + array[0]->start.minutes * 60 + array[0]->start.seconds);

    for (int i = 1; i < size; i++)
    {
        int current_seconds = (array[i]->finish.hours * 3600 + array[i]->finish.minutes * 60 + array[i]->finish.seconds) -
                              (array[i]->start.hours * 3600 + array[i]->start.minutes * 60 + array[i]->start.seconds);
        if (current_seconds < min_seconds)
        {
            min_seconds = current_seconds;
        }
    }

    time_value best_time;
    best_time.hours = min_seconds / 3600;
    best_time.minutes = (min_seconds % 3600) / 60;
    best_time.seconds = min_seconds % 60;

    return best_time;
}
