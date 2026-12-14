#include <iostream>
#include "marathon.h"
#include "file_reader.h"
#include "constants.h"


int main() {

    std::cout << "Laboratory work #8. GIT\n";
    std::cout << "Variant #1. marathon results.\n";
    std::cout << "Author: Vladislav Bobkov\n";

marathon_result* results[MAX_FILE_ROWS_COUNT];
int size;
try 
{
    read("data.txt", results, size);
    for (int i = 0; i < size; i++)
{
        std::cout << results[i]->number << '\n';
        std::cout << results[i]->participant.last_name << '\n';
        std::cout << results[i]->participant.first_name << '\n';
        std::cout << results[i]->participant.middle_name << '\n';
        std::cout << results[i]->start.hours << ' ' << results[i]->start.minutes << ' ' << results[i]->start.seconds << '\n';
        std::cout << results[i]->finish.hours << ' ' << results[i]->finish.minutes << ' ' << results[i]->finish.seconds << '\n';
        std::cout << results[i]->club << '\n';
        std::cout << '\n';
}
for (int i = 0; i < size; i++)
{
    delete results[i];
}
}
    catch (const char* error)
{
    std::cout << error << '\n';
}

return 0;
}
