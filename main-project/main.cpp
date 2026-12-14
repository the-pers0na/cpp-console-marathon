#include <iostream>
#include "marathon.h"
#include "file_reader.h"
#include "constants.h"
#include <iomanip>


int main() {

    std::cout << "Laboratory work #8. GIT\n";
    std::cout << "Variant #1. marathon results.\n";
    std::cout << "Author: Vladislav Bobkov\n";

    std::cout << "Group: 2\n";


marathon_result* results[MAX_FILE_ROWS_COUNT];
int size;
try 
{
    read("data.txt", results, size);
    for (int i = 0; i < size; i++)
{
    std::cout << "Номер........: " << results[i]->number << '\n';
    std::cout << "Участник.....: " << results[i]->participant.last_name << " "
                << results[i]->participant.first_name << " "
                << results[i]->participant.middle_name << '\n';
    std::cout << "Время старта.: " << std::setw(2) << std::setfill('0') << results[i]->start.hours << ":"
                << std::setw(2) << std::setfill('0') << results[i]->start.minutes << ":"
                << std::setw(2) << std::setfill('0') << results[i]->start.seconds << '\n';
    std::cout << "Время финиша.: " << std::setw(2) << std::setfill('0') << results[i]->finish.hours << ":"
                << std::setw(2) << std::setfill('0') << results[i]->finish.minutes << ":"
                << std::setw(2) << std::setfill('0') << results[i]->finish.seconds << '\n';
    std::cout << "Клуб.........: " << results[i]->club << '\n';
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
