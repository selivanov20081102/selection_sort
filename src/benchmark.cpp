#include "benchmark.h"

#include <chrono>
#include <cstdio>
#include <iomanip>
#include <ostream>
#include <random>
#include <stdexcept>

namespace sorting {

namespace {

using Clock = std::chrono::steady_clock;

double elapsed_ms(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

}  // namespace

std::vector<BenchmarkRow> run_benchmark() {
    std::mt19937 generator(kRandomSeed);
    std::uniform_int_distribution<int> distribution(kMinValue, kMaxValue);
    std::vector<BenchmarkRow> rows;
    for (std::size_t n : kBenchmarkSizes) {
        std::vector<int> source(n);
        for (int& value : source) {
            value = distribution(generator);
        }
        std::vector<int> naive_data;
        BenchmarkRow row;
        row.n = n;
        row.naive_ms = -1.0;
        for (int attempt = 0; attempt < kRepeats; ++attempt) {
            naive_data = source;
            Clock::time_point start = Clock::now();
            row.naive = selection_sort_naive(naive_data.data(), n);
            double ms = elapsed_ms(start);
            if (row.naive_ms < 0.0 || ms < row.naive_ms) {
                row.naive_ms = ms;
            }
        }
        if (!is_sorted_array(naive_data.data(), n)) {
            throw std::runtime_error("run_benchmark: наивное решение не отсортировало массив");
        }
        if (n <= kMaxRecursionDepth) {
            std::vector<int> recursive_data;
            row.recursive_ms = -1.0;
            for (int attempt = 0; attempt < kRepeats; ++attempt) {
                recursive_data = source;
                Clock::time_point start = Clock::now();
                row.recursive = selection_sort_recursive(recursive_data.data(), n);
                double ms = elapsed_ms(start);
                if (row.recursive_ms < 0.0 || ms < row.recursive_ms) {
                    row.recursive_ms = ms;
                }
            }
            row.recursive_run = true;
            if (!arrays_equal(naive_data.data(), recursive_data.data(), n)) {
                throw std::runtime_error("run_benchmark: решения дали разный результат");
            }
        }
        rows.push_back(row);
    }
    return rows;
}

void print_benchmark(std::ostream& out, const std::vector<BenchmarkRow>& rows) {
    out << std::fixed << std::setprecision(2);
    out << std::setw(8) << "n" << std::setw(14) << "naive, ms" << std::setw(16) << "recursive, ms"
        << std::setw(16) << "comparisons" << std::setw(10) << "swaps" << std::setw(12) << "depth"
        << '\n';
    for (const BenchmarkRow& row : rows) {
        out << std::setw(8) << row.n << std::setw(14) << row.naive_ms;
        if (row.recursive_run) {
            out << std::setw(16) << row.recursive_ms;
        } else {
            out << std::setw(16) << "-";
        }
        out << std::setw(16) << row.naive.comparisons << std::setw(10) << row.naive.swaps;
        if (row.recursive_run) {
            out << std::setw(12) << row.recursive.max_depth;
        } else {
            out << std::setw(12) << "-";
        }
        out << '\n';
    }
}

bool save_benchmark_csv(const std::string& path, const std::vector<BenchmarkRow>& rows) {
    std::FILE* file = std::fopen(path.c_str(), "w");
    if (file == nullptr) {
        return false;
    }
    bool ok = std::fprintf(file, "n,naive_ms,recursive_ms,comparisons,swaps,calls,max_depth\n") > 0;
    for (const BenchmarkRow& row : rows) {
        if (row.recursive_run) {
            ok = ok && std::fprintf(file, "%zu,%.3f,%.3f,%lld,%lld,%lld,%lld\n", row.n,
                                    row.naive_ms, row.recursive_ms, row.naive.comparisons,
                                    row.naive.swaps, row.recursive.calls,
                                    row.recursive.max_depth) > 0;
        } else {
            ok = ok && std::fprintf(file, "%zu,%.3f,,%lld,%lld,,\n", row.n, row.naive_ms,
                                    row.naive.comparisons, row.naive.swaps) > 0;
        }
    }
    return std::fclose(file) == 0 && ok;
}

}  // namespace sorting
