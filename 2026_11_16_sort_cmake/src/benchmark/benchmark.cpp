#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "sort.hpp"

struct SortInfo {
    const char* title;
    const char* func_name;
    void (*func)(int*, int);
};

int main(int argc, char** argv) {
    const std::vector<SortInfo> sorts = {
        {"Классический пузырёк",                "bubble_sort_classic",        biv::bubble_sort_classic},
        {"Оптимизированный пузырёк (ранний выход)", "bubble_sort_optimized",   biv::bubble_sort_optimized},
        {"Пузырёк с оптимизацией правой границы", "bubble_sort_right_bound",   biv::bubble_sort_right_bound},
        {"Шейкерная сортировка",                 "shaker_sort",                biv::shaker_sort},
        {"Шейкерная с оптимизацией правой границы", "shaker_sort_right_bound", biv::shaker_sort_right_bound},
        {"Чёт-нечет сортировка",                 "odd_even_sort",              biv::odd_even_sort},
        {"Сортировка расчёской",                 "comb_sort",                  biv::comb_sort},
        {"Сортировка выбором",                   "selection_sort",             biv::selection_sort},
        {"Сортировка вставками (классическая)",  "insertion_sort_classic",     biv::insertion_sort_classic},
        {"Сортировка вставками (бинарный поиск)", "insertion_sort_binary",     biv::insertion_sort_binary},
        {"Сортировка Шелла",                     "shell_sort",                 biv::shell_sort},
        {"Быстрая сортировка (медиана трёх)",    "quick_sort_median3",         biv::quick_sort_median3},
        {"Сортировка слиянием",                  "merge_sort",                 biv::merge_sort},
        {"Пирамидальная сортировка",             "heap_sort",                  biv::heap_sort},
        {"Introsort",                            "intro_sort",                 biv::intro_sort},
        {"MSD (поразрядная)",                    "radix_sort_msd",             biv::radix_sort_msd},
        {"LSD (поразрядная)",                    "radix_sort_lsd",             biv::radix_sort_lsd}
    };

    const std::vector<int> sizes = {10000, 100000};

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(-100000, 100000);

    std::vector<std::vector<double>> results(sorts.size(), std::vector<double>(sizes.size(), 0.0));

    for (std::size_t s = 0; s < sizes.size(); ++s) {
        int n = sizes[s];

        std::vector<int> base(n);
        for (int& x : base) {
            x = dist(rng);
        }

        for (std::size_t i = 0; i < sorts.size(); ++i) {
            std::vector<int> arr = base;

            auto start = std::chrono::steady_clock::now();
            sorts[i].func(arr.data(), n);
            auto end = std::chrono::steady_clock::now();

            std::chrono::duration<double, std::milli> elapsed = end - start;
            results[i][s] = elapsed.count();

            if (!std::is_sorted(arr.begin(), arr.end())) {
                std::cerr << "ERROR: " << sorts[i].func_name
                          << " did not sort array of size " << n << "\n";
                return 1;
            }
        }
    }

    std::string out_file = (argc > 1) ? argv[1] : "Readme.md";
    std::ofstream out(out_file);

    auto print_table = [&](std::ostream& os) {
        os << "# Библиотека сортировок — результаты замеров\n\n";
        os << "Замеры проводились для случайных целых чисел из диапазона `[-100000; 100000]`.\n";
        os << "Для каждой сортировки использовалась отдельная копия исходного массива.\n";
        os << "Сборка выполнялась в режиме `Release` (оптимизация компилятора).\n\n";
        os << "| Сортировка | 10 000 элементов (мс) | 100 000 элементов (мс) |\n";
        os << "|---|---:|---:|\n";
        for (std::size_t i = 0; i < sorts.size(); ++i) {
            os << "| " << sorts[i].title << " (`" << sorts[i].func_name << "`) | "
               << std::fixed << std::setprecision(3) << results[i][0] << " | "
               << results[i][1] << " |\n";
        }
    };

    print_table(std::cout);
    if (out.is_open()) {
        print_table(out);
        out.close();
        std::cout << "\nРезультаты сохранены в файл: " << out_file << "\n";
    } else {
        std::cerr << "Не удалось открыть файл для записи: " << out_file << "\n";
    }

    return 0;
}