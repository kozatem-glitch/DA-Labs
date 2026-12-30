#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <chrono>
#include <algorithm>
#include <vector>
#include <string>

// Подключаем твой монолитный C-файл как часть этого C++-файла,
// переименовав его main, чтобы он не конфликтовал с main benchmark.
#define main lab1_main
#include "lab1.c"
#undef main

using duration_t = std::chrono::microseconds;
const std::string DURATION_PREFIX = "us";
/*
using duration_t = std::chrono::milliseconds;
const std::string DURATION_PREFIX = "ms";
*/

int main()
{
    Vector* input = VectorCreate(100);      // твоя C-структура
    std::vector<KeyVal> input_stl;          // копия для std::sort

    char first, suffix[3];
    int num;
    unsigned long long value;
    while (scanf(" %c %d %2s %llu", &first, &num, suffix, &value) == 4)
    {
        KeyVal e;
        e.key = (first - 'A') * 676000 + num * 676
              + (suffix[0] - 'A') * 26 + (suffix[1] - 'A');
        e.val = value;
        VectorPushBack(input, e);
        input_stl.push_back(e);
    }

    std::cout << "Count of lines is " << VectorSize(input) << std::endl;

    // Измеряем время работы твоей сортировки.
    auto start_ts = std::chrono::system_clock::now();
    radixSort(input, input->size);
    auto end_ts = std::chrono::system_clock::now();
    uint64_t radix_ts = std::chrono::duration_cast<duration_t>(end_ts - start_ts).count();

    // Измеряем время работы std::sort.
    start_ts = std::chrono::system_clock::now();
    std::sort(input_stl.begin(), input_stl.end(),
              [](const KeyVal& a, const KeyVal& b){ return a.key < b.key; });
    end_ts = std::chrono::system_clock::now();
    uint64_t stl_ts = std::chrono::duration_cast<duration_t>(end_ts - start_ts).count();

    std::cout << "Radix sort time: " << radix_ts << DURATION_PREFIX << std::endl;
    std::cout << "STL sort time: "  << stl_ts  << DURATION_PREFIX << std::endl;

    VectorDestroy(&input);
    return 0;
}