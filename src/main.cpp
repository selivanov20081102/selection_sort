#include <exception>
#include <iostream>
#include <vector>

#include "array_io.h"
#include "benchmark.h"
#include "selection_sort.h"

int main() {
    using namespace sorting;
    try {
        std::size_t size = read_size(std::cin, std::cout);
        std::vector<int> original = read_array(std::cin, std::cout, size);
        std::vector<int> naive_data = original;
        std::vector<int> recursive_data = original;

        std::cout << "Исходный массив: ";
        print_array(std::cout, original.data(), size);

        SortStats naive = selection_sort_naive(naive_data.data(), size);
        SortStats recursive = selection_sort_recursive(recursive_data.data(), size);
        print_results(std::cout, "Наивное решение", naive_data.data(), size, naive);
        print_results(std::cout, "Рекурсивное решение", recursive_data.data(), size, recursive);
        print_comparison(std::cout, arrays_equal(naive_data.data(), recursive_data.data(), size));

        std::cout << "\nЗамеры эффективности (около 30 секунд)...\n";
        std::vector<BenchmarkRow> rows = run_benchmark();
        print_benchmark(std::cout, rows);
        if (save_benchmark_csv("benchmark.csv", rows)) {
            std::cout << "Результаты сохранены в benchmark.csv\n";
        } else {
            std::cout << "Ошибка: не удалось записать benchmark.csv\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
