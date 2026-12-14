#include <iostream>
#include <iomanip>
#include "marathon.h"
#include "file_reader.h"
#include "filter.h"
#include "sort.h"
#include "constants.h"
#include "processing.h"


void output(marathon_result* result)
{
    std::cout << "Номер........: " << result->number << '\n';
    std::cout << "Участник.....: " << result->participant.last_name << " "
              << result->participant.first_name << " "
              << result->participant.middle_name << '\n';
    std::cout << "Время старта.: " << std::setw(2) << std::setfill('0') << result->start.hours << ":"
              << std::setw(2) << std::setfill('0') << result->start.minutes << ":"
              << std::setw(2) << std::setfill('0') << result->start.seconds << '\n';
    std::cout << "Время финиша.: " << std::setw(2) << std::setfill('0') << result->finish.hours << ":"
              << std::setw(2) << std::setfill('0') << result->finish.minutes << ":"
              << std::setw(2) << std::setfill('0') << result->finish.seconds << '\n';
    std::cout << "Клуб.........: " << result->club << '\n';
    std::cout << '\n';
}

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
        int filter_choice;
        std::cin >> filter_choice;
        std::cout << '\n';

        marathon_result** current_array = results;
        int current_size = size;
        marathon_result** filtered = nullptr;

        if (filter_choice == 1)
        {
            filtered = filter(results, size, check_by_club, current_size);
            current_array = filtered;
        }
        else if (filter_choice == 2)
        {
            filtered = filter(results, size, check_by_time, current_size);
            current_array = filtered;
        }

        std::cout << "Выберите метод сортировки:\n";
        std::cout << "1. Пузырьковая сортировка (Bubble sort)\n";
        std::cout << "2. Быстрая сортировка (Quick sort)\n";
        std::cout << "0. Без сортировки\n";
        std::cout << "Ваш выбор: ";
        int sort_method;
        std::cin >> sort_method;
        std::cout << '\n';

        if (sort_method == 1 || sort_method == 2)
        {
            std::cout << "Выберите критерий сортировки:\n";
            std::cout << "1. По возрастанию времени забега\n";
            std::cout << "2. По названию клуба, внутри клуба по фамилии\n";
            std::cout << "Ваш выбор: ";
            int sort_criterion;
            std::cin >> sort_criterion;
            std::cout << '\n';

            void (*sort_functions[2])(marathon_result*[], int, int (*)(marathon_result*, marathon_result*)) = {
                bubble_sort,
                quick_sort
            };
            int (*compare_functions[2])(marathon_result*, marathon_result*) = {
                compare_by_time,
                compare_by_club_and_name
            };

            if (sort_criterion == 1 || sort_criterion == 2)
            {
                sort_functions[sort_method - 1](current_array, current_size, compare_functions[sort_criterion - 1]);
            }
        }

        for (int i = 0; i < current_size; i++)
        {
            output(current_array[i]);
        }
        if (current_size > 0)
{
            time_value best = process(current_array, current_size);
            std::cout << "Лучшее время марафона: "
              << std::setw(2) << std::setfill('0') << best.hours << ":"
              << std::setw(2) << std::setfill('0') << best.minutes << ":"
              << std::setw(2) << std::setfill('0') << best.seconds << "\n\n";
}


        if (filtered != nullptr)
        {
            delete[] filtered;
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
