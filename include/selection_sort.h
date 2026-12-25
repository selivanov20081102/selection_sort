/**
 * @file selection_sort.h
 * @brief Сортировка выбором: наивное решение и решение методом уменьшения размера задачи.
 */
#pragma once

#include <cstddef>

namespace sorting {

/** @brief Наибольший размер массива для рекурсивного решения (ограничение стека). */
inline constexpr std::size_t kMaxRecursionDepth = 50000;

/** @brief Счетчики ключевых операций, измеренные во время сортировки. */
struct SortStats {
    long long comparisons = 0;  ///< Число сравнений элементов.
    long long swaps = 0;        ///< Число обменов элементов.
    long long calls = 0;        ///< Число рекурсивных вызовов (для наивного решения 0).
    long long max_depth = 0;    ///< Наибольшая глубина рекурсии (для наивного решения 0).
};

/**
 * @brief Наивное решение методом «грубой силы»: два вложенных цикла.
 * @param data Массив (изменяется на месте).
 * @param size Число элементов.
 * @return Счетчики операций.
 * @exception std::invalid_argument Если data равен nullptr при size > 0.
 * @note Время Θ(n²), дополнительная память O(1).
 */
SortStats selection_sort_naive(int* data, std::size_t size);

/**
 * @brief Решение методом уменьшения размера задачи: рекурсия на массиве, меньшем на 1 элемент.
 * @param data Массив (изменяется на месте).
 * @param size Число элементов.
 * @return Счетчики операций.
 * @exception std::invalid_argument Если data равен nullptr при size > 0.
 * @exception std::length_error Если size больше kMaxRecursionDepth.
 * @note Время Θ(n²), дополнительная память O(n) (стек).
 */
SortStats selection_sort_recursive(int* data, std::size_t size);

/**
 * @brief Проверка, что массив отсортирован по неубыванию.
 * @param data Массив.
 * @param size Число элементов.
 * @return true, если массив отсортирован (пустой тоже).
 */
bool is_sorted_array(const int* data, std::size_t size);

/**
 * @brief Поэлементное сравнение двух массивов одинакового размера.
 * @param a Первый массив.
 * @param b Второй массив.
 * @param size Число элементов.
 * @return true, если все элементы совпадают.
 */
bool arrays_equal(const int* a, const int* b, std::size_t size);

}  // namespace sorting
