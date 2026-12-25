#include "array_io.h"

#include <climits>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>

namespace sorting {

namespace {

/// Сбрасывает состояние ошибки и пропускает остаток строки.
void skip_bad_input(std::istream& in) {
    in.clear();
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

}  // namespace

std::size_t read_size(std::istream& in, std::ostream& out) {
    while (true) {
        out << "Введите количество элементов (0-" << kMaxInputSize << "): ";
        long long value = 0;
        if (in >> value) {
            if (value >= 0 && value <= static_cast<long long>(kMaxInputSize)) {
                return static_cast<std::size_t>(value);
            }
            out << "Ошибка: размер должен быть от 0 до " << kMaxInputSize << ".\n";
            continue;
        }
        if (in.eof()) {
            throw std::runtime_error("read_size: ввод закончился");
        }
        skip_bad_input(in);
        out << "Ошибка: введите целое число.\n";
    }
}

std::vector<int> read_array(std::istream& in, std::ostream& out, std::size_t size) {
    std::vector<int> data;
    data.reserve(size);
    while (data.size() < size) {
        out << "Элемент " << data.size() + 1 << ": ";
        long long value = 0;
        if (in >> value) {
            if (value >= INT_MIN && value <= INT_MAX) {
                data.push_back(static_cast<int>(value));
            } else {
                out << "Ошибка: число не помещается в int.\n";
            }
            continue;
        }
        if (in.eof()) {
            throw std::runtime_error("read_array: ввод закончился");
        }
        skip_bad_input(in);
        out << "Ошибка: введите целое число.\n";
    }
    return data;
}

void print_array(std::ostream& out, const int* data, std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
        out << data[i] << ' ';
    }
    out << '\n';
}

void print_results(std::ostream& out, const std::string& title, const int* data,
                   std::size_t size, const SortStats& stats) {
    out << title << ": ";
    print_array(out, data, size);
    out << "  сравнений: " << stats.comparisons << ", обменов: " << stats.swaps;
    if (stats.calls > 0) {
        out << ", вызовов: " << stats.calls << ", глубина рекурсии: " << stats.max_depth;
    }
    out << '\n';
}

void print_comparison(std::ostream& out, bool same) {
    out << "Решения дали " << (same ? "одинаковый" : "РАЗНЫЙ") << " результат.\n";
}

}  // namespace sorting
