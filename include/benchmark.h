/**
 * @file benchmark.h
 * @brief Замеры времени и числа операций двух решений на массивах растущего размера.
 */
#pragma once

#include <array>
#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

#include "selection_sort.h"

namespace sorting {

/** @brief Размеры массивов для замеров (удваиваются). */
inline constexpr std::array<std::size_t, 7> kBenchmarkSizes = {1000,  2000,  4000, 8000,
                                                               16000, 32000, 64000};
/** @brief Зерно генератора случайных чисел: данные одинаковы при каждом запуске. */
inline constexpr unsigned kRandomSeed = 2026;
/** @brief Сколько раз повторяется замер каждого решения (берется лучшее время). */
inline constexpr int kRepeats = 3;
/** @brief Границы случайных значений массива. */
inline constexpr int kMinValue = -1000000;
inline constexpr int kMaxValue = 1000000;

/** @brief Результат замера для одного размера массива. */
struct BenchmarkRow {
    std::size_t n = 0;           ///< Размер массива.
    double naive_ms = 0.0;       ///< Время наивного решения, мс.
    double recursive_ms = 0.0;   ///< Время рекурсивного решения, мс (если запускалось).
    bool recursive_run = false;  ///< Запускалось ли рекурсивное решение.
    SortStats naive;             ///< Счетчики наивного решения.
    SortStats recursive;         ///< Счетчики рекурсивного решения.
};

/**
 * @brief Замеры на случайных массивах из kBenchmarkSizes.
 * @return Строки результатов по возрастанию размера.
 * @exception std::runtime_error Если решения дали разный или неотсортированный результат.
 */
std::vector<BenchmarkRow> run_benchmark();

/**
 * @brief Вывод таблицы результатов замеров.
 * @param out Поток вывода.
 * @param rows Результаты замеров.
 */
void print_benchmark(std::ostream& out, const std::vector<BenchmarkRow>& rows);

/**
 * @brief Сохранение результатов в CSV-файл.
 * @param path Путь к файлу.
 * @param rows Результаты замеров.
 * @return true, если файл записан полностью.
 */
bool save_benchmark_csv(const std::string& path, const std::vector<BenchmarkRow>& rows);

}  // namespace sorting
