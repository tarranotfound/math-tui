#include "math_tui/calculator.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>

namespace {
int failures = 0;

void expect_near(std::string_view expression, double expected) {
    try {
        const double actual = math_tui::evaluate(expression);
        if (std::abs(actual - expected) > 1e-10) {
            std::cerr << "FAIL: " << expression << " expected " << expected
                      << ", got " << actual << '\n';
            ++failures;
        }
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << expression << " threw " << error.what() << '\n';
        ++failures;
    }
}

void expect_error(std::string_view expression) {
    try {
        (void)math_tui::evaluate(expression);
        std::cerr << "FAIL: expected an error for " << expression << '\n';
        ++failures;
    } catch (const math_tui::ParseError&) {
        // Expected.
    }
}

void expect_error_at(std::string_view expression, std::size_t position) {
    try {
        (void)math_tui::evaluate(expression);
        std::cerr << "FAIL: expected an error for " << expression << '\n';
        ++failures;
    } catch (const math_tui::ParseError& error) {
        if (error.position() != position) {
            std::cerr << "FAIL: expected error at " << position << ", got "
                      << error.position() << '\n';
            ++failures;
        }
    }
}
}

int main() {
    expect_near("2 + 3", 5.0);
    expect_near("8 - 3 * 2", 2.0);
    expect_near("(8 - 3) * 2", 10.0);
    expect_near("7 / 2", 3.5);
    expect_near("-4 + 6", 2.0);
    expect_near("1.25 + .75", 2.0);
    expect_near("--5", 5.0);
    expect_near(" 2 + (3 * 4) ", 14.0);

    expect_error("");
    expect_error("1 / 0");
    expect_error("(2 + 3");
    expect_error("2 +");
    expect_error("2 3");
    expect_error(".");

    expect_near("10 - 3 - 2", 5.0);

    expect_near("24 / 3 / 2", 4.0);

    expect_near("2 * -3", -6.0);

    expect_near("-(2 + 3)", -5.0);

    expect_near("(-2) * (-3)", 6.0);

    expect_near("0.1 + 0.2", 0.3);

    expect_near("0007 + 1", 8.0);

    expect_near("12. + .5", 12.5);

    expect_near("\t2 + 3\n", 5.0);
    expect_near("\v2 + 3\f", 5.0);

    expect_near("2 * (3 + (4 * 5))", 46.0);

    expect_near("18 / -3", -6.0);

    expect_near("2 + 3 * 4 - 5", 9.0);

    expect_near("1 - (2 - (3 - 4))", -2.0);

    expect_near("((((7))))", 7.0);

    expect_error("1 / (2 - 2)");

    std::string overflowing_expression = "1";
    for (int i = 0; i < 308; ++i) {
        overflowing_expression += " * 10";
    }
    overflowing_expression += " * 2";
    expect_error_at(overflowing_expression,
                    overflowing_expression.rfind('*'));

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "All calculator tests passed\n";
    return EXIT_SUCCESS;
}
