#include "algorithms.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

int Algorithms::minimumPositive(const std::vector<int>& values) const {
    if (values.empty()) throw std::invalid_argument("Empty array");
    for (int value : values) {
        if (value <= 0) throw std::invalid_argument("Positive values required");
    }
    return *std::min_element(values.begin(), values.end());
}

long long Algorithms::sum(const std::vector<int>& values) const {
    if (values.empty()) throw std::invalid_argument("Empty array");
    long long result = 0;
    for (int value : values) result += value;
    return result;
}

unsigned long long Algorithms::fibonacci(int n) const {
    if (n < 0 || n > 93) throw std::invalid_argument("Index must be 0..93");
    if (n == 0) return 0;
    unsigned long long a = 0, b = 1;
    for (int i = 1; i < n; ++i) {
        const auto next = a + b;
        a = b;
        b = next;
    }
    return b;
}

double Algorithms::current(double voltage, double resistance) const {
    if (!std::isfinite(voltage) || !std::isfinite(resistance) || resistance <= 0)
        throw std::invalid_argument("Finite voltage and positive resistance required");
    return voltage / resistance;
}
