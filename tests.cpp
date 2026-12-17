#include "algorithms.hpp"
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

int passed = 0, failed = 0;

template<class F>
void test(const char* name, F action) {
    try {
        if (!action()) throw std::runtime_error("Unexpected result");
        ++passed;
        std::cout << "[PASS] " << name << '\n';
    } catch (const std::exception& error) {
        ++failed;
        std::cout << "[FAIL] " << name << ": " << error.what() << '\n';
    }
}

template<class F>
bool rejects(F action) {
    try { action(); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}

int main() {
    Algorithms a;
    test("minimum: positive array", [&]{ return a.minimumPositive({8, 2, 5}) == 2; });
    test("minimum: empty array", [&]{ return rejects([&]{ a.minimumPositive({}); }); });
    test("minimum: nonpositive value", [&]{ return rejects([&]{ a.minimumPositive({4, 0}); }); });
    test("sum: all negative", [&]{ return a.sum({-4, -6, -2}) == -12; });
    test("sum: mixed values", [&]{ return a.sum({-4, 6, -2}) == 0; });
    test("sum: empty array", [&]{ return rejects([&]{ a.sum({}); }); });
    test("fibonacci: F(10)", [&]{ return a.fibonacci(10) == 55; });
    test("fibonacci: F(0)", [&]{ return a.fibonacci(0) == 0; });
    test("fibonacci: F(93)", [&]{ return a.fibonacci(93) == 12200160415121876738ULL; });
    test("fibonacci: negative index", [&]{ return rejects([&]{ a.fibonacci(-1); }); });
    test("fibonacci: overflow index", [&]{ return rejects([&]{ a.fibonacci(94); }); });
    test("current: 12 V / 4 ohm", [&]{ return std::abs(a.current(12, 4) - 3) < 1e-9; });
    test("current: zero resistance", [&]{ return rejects([&]{ a.current(12, 0); }); });
    test("current: negative resistance", [&]{ return rejects([&]{ a.current(12, -4); }); });
    test("current: infinite resistance", [&]{ return rejects([&]{ a.current(12, std::numeric_limits<double>::infinity()); }); });
    test("current: invalid voltage", [&]{ return rejects([&]{ a.current(std::numeric_limits<double>::quiet_NaN(), 4); }); });
    std::cout << "Passed: " << passed << ", failed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
