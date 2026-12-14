#include <iostream>
#include <iomanip>
#include "marathon.h"
#include "file_reader.h"
#include "filter.h"
#include "constants.h"

int main()
{
    std::cout << "Laboratory work #8. GIT\n";
    std::cout << "Variant #1. Marathon results.\n";
    std::cout << "Author: Vladislav Bobkov\n";
    std::cout << "Group: 2\n\n";

    marathon_result* results[MAX_FILE_ROWS_COUNT];
int size;
try
{
    read("data.txt", results, size);
    std::cout << "Выберите фильтр:\n";
    std::cout << "1. Все участники клуба \"Спартак\"\n";
    std::cout << "2. Участники с результатом лучше 2:50:00\n";
    std::cout << "0. Вывести всех участников\n";
    std::cout << "Ваш выбор: ";
    int choice;
    std::cin >> choice;
    std::cout << '\n';

    bool (*check_function)(marathon_result*) = nullptr;
    if (choice == 1)
    {
        check_function = check_by_club;
    }
    else if (choice == 2)
    {
        check_function = check_by_time;
    }

    if (check_function != nullptr)
    {
        int new_size;
        marathon_result** filtered = filter(results, size, check_function, new_size);
        for (int i = 0; i < new_size; i++)
        {
            std::cout << "Номер........: " << filtered[i]->number << '\n';
            std::cout << "Участник.....: " << filtered[i]->participant.last_name << " "
                        << filtered[i]->participant.first_name << " "
                        << filtered[i]->participant.middle_name << '\n';
            std::cout << "Время старта.: " << std::setw(2) << std::setfill('0') << filtered[i]->start.hours << ":"
                        << std::setw(2) << std::setfill('0') << filtered[i]->start.minutes << ":"
                        << std::setw(2) << std::setfill('0') << filtered[i]->start.seconds << '\n';
            std::cout << "Время финиша.: " << std::setw(2) << std::setfill('0') << filtered[i]->finish.hours << ":"
                        << std::setw(2) << std::setfill('0') << filtered[i]->finish.minutes << ":"
                        << std::setw(2) << std::setfill('0') << filtered[i]->finish.seconds << '\n';
            std::cout << "Клуб.........: " << filtered[i]->club << '\n';
            std::cout << '\n';
        }
        delete[] filtered;
    }
    else
    {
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
