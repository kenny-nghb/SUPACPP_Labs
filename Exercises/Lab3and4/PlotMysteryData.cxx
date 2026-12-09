// PlotMysteryData.cxx
// Author: [your name]
// Date: 2026-12-09
// Tests the default FiniteFunction by plotting it alongside the mystery data.

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "FiniteFunctions.h"

// Plot the default function (1/(1+x^2)) alongside the mystery data.
// The plot is written by the FiniteFunction destructor, so the object must go out of scope
// at the end of main (it does here).
int main() {
    std::string datafile = "Data/MysteryData20000.txt";

    // The data file holds one value per line
    std::vector<double> points;
    std::ifstream in(datafile);
    if (!in.is_open()) {
        std::cerr << "Error: Could not open " << datafile << std::endl;
        return -1;
    }
    double value;
    while (in >> value) {
        points.push_back(value);
    }
    in.close();
    std::cout << "Read " << points.size() << " values from " << datafile << std::endl;

    // Range chosen to cover the data (roughly -6.4 to 9.9)
    FiniteFunction f(-7.0, 10.0, "default_function_vs_mystery_data");
    f.plotFunction();
    f.plotData(points, 200, true);

    return 0;
}
