// TestFiniteFunctions.cxx
// Author: [your name]
// Date: 2026-12-09
// Checks the integral of the default FiniteFunction against the exact value.

#include <cmath>
#include <iostream>

#include "FiniteFunctions.h"

// Quick check of FiniteFunction using the default function 1/(1+x^2),
// whose integral over [a, b] is atan(b) - atan(a).
int main() {
    FiniteFunction f(0.0, 1.0, "inv_x_squared");

    f.printInfo();

    double numerical = f.integral(1000);
    double exact = std::atan(1.0) - std::atan(0.0); // pi/4

    std::cout << "Integral over [" << f.rangeMin() << ", " << f.rangeMax() << "]" << std::endl;
    std::cout << "  numerical: " << numerical << std::endl;
    std::cout << "  exact:     " << exact << std::endl;
    std::cout << "  difference: " << std::fabs(numerical - exact) << std::endl;

    return 0;
}
