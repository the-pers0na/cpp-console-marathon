#include <iostream>
#include <cassert>
#include "../main-project/marathon.h"
#include "../main-project/processing.h"

marathon_result* create_item(int sh, int sm, int ss, int fh, int fm, int fs)
{
    marathon_result* item = new marathon_result;
    item->number = 1;
    item->start = { sh, sm, ss };
    item->finish = { fh, fm, fs };
    return item;
}

void test_best_time_in_middle()
{
    marathon_result* arr[3];
    arr[0] = create_item(10, 0, 0, 12, 30, 15); // 02:30:15
    arr[1] = create_item(9, 30, 0, 11, 45, 10); // 02:15:10 (лучшее)
    arr[2] = create_item(10, 0, 0, 13, 5, 40);  // 03:05:40

    time_value res = process(arr, 3);
    assert(res.hours == 2 && res.minutes == 15 && res.seconds == 10);

    for (int i = 0; i < 3; i++) delete arr[i];
    std::cout << "Test 1 (best in middle): PASSED\n";
}

void test_different_start_times()
{
    marathon_result* arr[3];
    arr[0] = create_item(10, 15, 0, 12, 40, 10); // 02:25:10 (лучшее, хотя финиш позже)
    arr[1] = create_item(9, 30, 0, 12, 10, 5);   // 02:40:05
    arr[2] = create_item(10, 0, 0, 12, 30, 0);   // 02:30:00

    time_value res = process(arr, 3);
    assert(res.hours == 2 && res.minutes == 25 && res.seconds == 10);

    for (int i = 0; i < 3; i++) delete arr[i];
    std::cout << "Test 2 (different start times): PASSED\n";
}

void test_one_second_difference()
{
    marathon_result* arr[2];
    arr[0] = create_item(10, 0, 0, 12, 50, 1); // 02:50:01
    arr[1] = create_item(10, 0, 0, 12, 50, 0); // 02:50:00 (лучшее на 1 сек)

    time_value res = process(arr, 2);
    assert(res.hours == 2 && res.minutes == 50 && res.seconds == 0);

    for (int i = 0; i < 2; i++) delete arr[i];
    std::cout << "Test 3 (one second difference): PASSED\n";
}

int main()
{
    test_best_time_in_middle();
    test_different_start_times();
    test_one_second_difference();

    std::cout << "\nAll unit tests passed successfully!\n";
    return 0;
}
