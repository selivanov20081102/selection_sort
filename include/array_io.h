/**
 * @file array_io.h
 * @brief Ввод массива с клавиатуры и вывод результатов сортировки.
 */
#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

#include "selection_sort.h"

namespace sorting {

/** @brief Наибольшее число элементов, принимаемое при вводе. */
inline constexpr std::size_t kMaxInputSize = 1000;

/**
 * @brief Ввод количества элементов с повторным запросом при ошибке.
 * @param in Поток ввода.
 * @param out Поток для приглашений и сообщений об ошибках.
 * @return Число элементов от 0 до kMaxInputSize.
 * @exception std::runtime_error Если поток ввода закончился.
 */
std::size_t read_size(std::istream& in, std::ostream& out);

/**
 * @brief Ввод элементов массива с повторным запросом при ошибке.
 * @param in Поток ввода.
 * @param out Поток для приглашений и сообщений об ошибках.
 * @param size Число элементов.
 * @return Введенный массив.
 * @exception std::runtime_error Если поток ввода закончился.
 */
std::vector<int> read_array(std::istream& in, std::ostream& out, std::size_t size);

/**
 * @brief Вывод массива в одну строку.
 * @param out Поток вывода.
 * @param data Массив.
 * @param size Число элементов.
 */
void print_array(std::ostream& out, const int* data, std::size_t size);

/**
 * @brief Вывод отсортированного массива и счетчиков операций.
 * @param out Поток вывода.
 * @param title Название решения.
 * @param data Отсортированный массив.
 * @param size Число элементов.
 * @param stats Счетчики операций.
 */
void print_results(std::ostream& out, const std::string& title, const int* data,
                   std::size_t size, const SortStats& stats);

/**
 * @brief Вывод результата сравнения двух решений.
 * @param out Поток вывода.
 * @param same true, если решения дали одинаковый результат.
 */
void print_comparison(std::ostream& out, bool same);

}  // namespace sorting
