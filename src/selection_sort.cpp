#include "selection_sort.h"

#include <stdexcept>
#include <utility>

namespace sorting {

namespace {

/// Индекс минимального элемента в части массива [start, size).
std::size_t find_min_index(const int* data, std::size_t size, std::size_t start,
                           SortStats& stats) {
    std::size_t min_index = start;
    for (std::size_t j = start + 1; j < size; ++j) {
        ++stats.comparisons;
        if (data[j] < data[min_index]) {
            min_index = j;
        }
    }
    return min_index;
}

/// Один шаг рекурсии: ставит минимум части [start, size) на место start и сортирует остаток.
void sort_from(int* data, std::size_t size, std::size_t start, long long depth,
               SortStats& stats) {
    ++stats.calls;
    if (depth > stats.max_depth) {
        stats.max_depth = depth;
    }
    if (size - start < 2) {
        return;
    }
    std::size_t min_index = find_min_index(data, size, start, stats);
    if (min_index != start) {
        std::swap(data[start], data[min_index]);
        ++stats.swaps;
    }
    sort_from(data, size, start + 1, depth + 1, stats);
}

}  // namespace

SortStats selection_sort_naive(int* data, std::size_t size) {
    if (data == nullptr && size > 0) {
        throw std::invalid_argument("selection_sort_naive: массив не передан");
    }
    SortStats stats;
    for (std::size_t i = 0; i + 1 < size; ++i) {
        std::size_t min_index = i;
        for (std::size_t j = i + 1; j < size; ++j) {
            ++stats.comparisons;
            if (data[j] < data[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            std::swap(data[i], data[min_index]);
            ++stats.swaps;
        }
    }
    return stats;
}

SortStats selection_sort_recursive(int* data, std::size_t size) {
    if (data == nullptr && size > 0) {
        throw std::invalid_argument("selection_sort_recursive: массив не передан");
    }
    if (size > kMaxRecursionDepth) {
        throw std::length_error("selection_sort_recursive: массив слишком велик для рекурсии");
    }
    SortStats stats;
    if (size > 0) {
        sort_from(data, size, 0, 1, stats);
    }
    return stats;
}

bool is_sorted_array(const int* data, std::size_t size) {
    for (std::size_t i = 1; i < size; ++i) {
        if (data[i - 1] > data[i]) {
            return false;
        }
    }
    return true;
}

bool arrays_equal(const int* a, const int* b, std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

}  // namespace sorting
