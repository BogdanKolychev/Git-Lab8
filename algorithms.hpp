#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP
#include <vector>

class Algorithms {
public:
    int minimumPositive(const std::vector<int>& values) const;
    long long sum(const std::vector<int>& values) const;
    unsigned long long fibonacci(int n) const;
    double current(double voltage, double resistance) const;
};
#endif
