#include "filter.h"
#include <cstring>

marathon_result** filter(marathon_result* array[], int size, bool (*check)(marathon_result* element), int& result_size)
{
    marathon_result** result = new marathon_result*[size];
    result_size = 0;
    for (int i = 0; i < size; i++)
    {
        if (check(array[i]))
        {
            result[result_size++] = array[i];
        }
    }
    return result;
}

bool check_by_club(marathon_result* element)
{
    return std::strcmp(element->club, "Спартак") == 0;
}

bool check_by_time(marathon_result* element)
{
    int start_sec = element->start.hours * 3600 + element->start.minutes * 60 + element->start.seconds;
    int finish_sec = element->finish.hours * 3600 + element->finish.minutes * 60 + element->finish.seconds;
    return (finish_sec - start_sec) < (2 * 3600 + 50 * 60);
}
