#include <algorithm>
#include <climits>
#include <functional>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "selection_sort.h"

using namespace sorting;

namespace {

int failures = 0;

void check(bool condition, const std::string& what) {
    if (!condition) {
        ++failures;
        std::cout << "    ПРОВЕРКА НЕ ПРОЙДЕНА: " << what << '\n';
    }
}

using Solver = std::function<SortStats(int*, std::size_t)>;

/// Оба решения должны дать тот же результат, что и std::sort.
void check_both(std::vector<int> data, const std::string& what) {
    std::vector<int> expected = data;
    std::sort(expected.begin(), expected.end());
    std::vector<int> a = data;
    std::vector<int> b = data;
    selection_sort_naive(a.data(), a.size());
    selection_sort_recursive(b.data(), b.size());
    check(a == expected, what + " (наивное)");
    check(b == expected, what + " (рекурсивное)");
}

template <class Ex>
bool throws(const std::function<void()>& action) {
    try {
        action();
    } catch (const Ex&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

void run(int number, const std::string& name, const std::function<void()>& test) {
    int before = failures;
    try {
        test();
    } catch (const std::exception& e) {
        ++failures;
        std::cout << "    неожиданное исключение: " << e.what() << '\n';
    }
    std::cout << (failures == before ? "[ OK ] " : "[FAIL] ") << number << ". " << name << '\n';
}

}  // namespace

int main() {
    run(1, "типичный массив 5 3 8 1 9 2", [] { check_both({5, 3, 8, 1, 9, 2}, "типичный"); });

    run(2, "случайный массив из 20 элементов", [] {
        std::mt19937 gen(1);
        std::vector<int> data(20);
        for (int& x : data) x = static_cast<int>(gen() % 100) - 50;
        check_both(data, "случайный");
    });

    run(3, "пустой массив: без ошибок и сравнений", [] {
        SortStats a = selection_sort_naive(nullptr, 0);
        SortStats b = selection_sort_recursive(nullptr, 0);
        check(a.comparisons == 0 && b.comparisons == 0, "нет сравнений");
        check(b.calls == 0, "нет вызовов");
    });

    run(4, "nullptr при размере 5: invalid_argument", [] {
        check(throws<std::invalid_argument>([] { selection_sort_naive(nullptr, 5); }), "наивное");
        check(throws<std::invalid_argument>([] { selection_sort_recursive(nullptr, 5); }),
              "рекурсивное");
    });

    run(5, "один элемент", [] {
        check_both({42}, "один элемент");
        int x = 42;
        check(selection_sort_naive(&x, 1).comparisons == 0, "нет сравнений");
    });

    run(6, "отсортированный массив: 0 обменов", [] {
        std::vector<int> data = {1, 2, 3, 4, 5};
        check(selection_sort_naive(data.data(), data.size()).swaps == 0, "наивное");
        check(selection_sort_recursive(data.data(), data.size()).swaps == 0, "рекурсивное");
    });

    run(7, "массив в обратном порядке", [] { check_both({9, 8, 7, 6, 5, 4, 3, 2, 1}, "обратный"); });

    run(8, "повторяющиеся и отрицательные числа", [] {
        check_both({3, -1, 3, -1, 0, 0, -7, 3}, "повторы и отрицательные");
    });

    run(9, "максимальные допустимые значения INT_MIN и INT_MAX", [] {
        check_both({INT_MAX, 0, INT_MIN, INT_MAX, INT_MIN, -1}, "INT_MIN и INT_MAX");
    });

    run(10, "число сравнений равно n(n - 1)/2", [] {
        std::vector<int> data(100);
        for (int i = 0; i < 100; ++i) data[i] = (i * 37) % 101;
        std::vector<int> copy = data;
        check(selection_sort_naive(data.data(), 100).comparisons == 100 * 99 / 2, "наивное");
        check(selection_sort_recursive(copy.data(), 100).comparisons == 100 * 99 / 2,
              "рекурсивное");
    });

    run(11, "число вызовов и глубина рекурсии равны n", [] {
        std::vector<int> data(100);
        for (int i = 0; i < 100; ++i) data[i] = 100 - i;
        SortStats s = selection_sort_recursive(data.data(), data.size());
        check(s.calls == 100, "вызовы");
        check(s.max_depth == 100, "глубина");
    });

    run(12, "размер больше kMaxRecursionDepth: length_error", [] {
        std::vector<int> data(kMaxRecursionDepth + 1, 1);
        check(throws<std::length_error>(
                  [&] { selection_sort_recursive(data.data(), data.size()); }),
              "рекурсивное");
    });

    run(13, "200 случайных массивов размером от 0 до 199 совпадают с std::sort", [] {
        std::mt19937 gen(2026);
        for (int size = 0; size < 200; ++size) {
            std::vector<int> data(static_cast<std::size_t>(size));
            for (int& x : data) x = static_cast<int>(gen() % 2001) - 1000;
            check_both(data, "размер " + std::to_string(size));
        }
    });

    std::cout << (failures == 0 ? "\nВсе проверки пройдены.\n" : "\nЕсть непройденные проверки.\n");
    return failures == 0 ? 0 : 1;
}
