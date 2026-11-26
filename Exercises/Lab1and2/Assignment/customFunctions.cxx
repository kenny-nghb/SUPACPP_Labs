#include "customFunctions.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>

double vec_mag(double a, double b) {
    return std::sqrt(a * a + b * b);
}

std::vector<DataPoint> readDataPoints(const std::string& filename) {
    std::vector<DataPoint> dataPoints;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return dataPoints; // Return empty vector on error
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line == "x,y" || line == "x, y") {
            continue; // Skip the header line
        }

        std::istringstream iss(line);
        double x, y;
        char comma;
        if (iss >> x >> comma >> y && comma == ',') {
            dataPoints.emplace_back(x, y, vec_mag(x, y));
        } else {
            std::cerr << "Error: Invalid data format in line: " << line << std::endl;
        }
    }

    file.close();
    return dataPoints;
}

void print(std::ostream& os, const std::string& label, double value) {
    os << label << ": " << value << std::endl;
}

void print(std::ostream& os, const std::string& label, const DataPoint& point) {
    os << label << ": (" << std::get<0>(point) << ", " << std::get<1>(point) << ")" << std::endl;
}

void print(std::ostream& os, const std::string& label, const std::string& text) {
    os << label << ": " << text << std::endl;
}

int printNDataPoints(std::ostream& os, const std::vector<DataPoint>& dataPoints, int n) {
    if (n > static_cast<int>(dataPoints.size())) {
        std::cerr << "Error: Requested number of data points exceeds available data." << std::endl;
        // print first 5 data points, or all of them if there are fewer than 5
        n = std::min(5, static_cast<int>(dataPoints.size()));
    }
    for (int i = 0; i < n; ++i) {
        print(os, "Data Point " + std::to_string(i + 1), dataPoints[i]);
    }
    return 0;
}

int printMagnitudes(std::ostream& os, const std::vector<DataPoint>& dataPoints) {
    for (std::size_t i = 0; i < dataPoints.size(); ++i) {
        print(os, "Data Point " + std::to_string(i + 1) + " Magnitude", std::get<2>(dataPoints[i]));
    }
    return 0;
}

double chiSquared(const std::vector<DataPoint>& dataPoints, const std::vector<double>& sigmas, double m, double c) {
    double chi2 = 0.0;
    for (std::size_t i = 0; i < dataPoints.size(); ++i) {
        double residual = std::get<1>(dataPoints[i]) - (m * std::get<0>(dataPoints[i]) + c);
        double pull = residual / sigmas[i];
        chi2 += pull * pull;
    }
    return chi2;
}

double chiSquaredPerDOF(const std::vector<DataPoint>& dataPoints, const std::vector<double>& sigmas, double m, double c) {
    // Two parameters (m and c) are fitted, so NDOF = N - 2
    int ndof = static_cast<int>(dataPoints.size()) - 2;
    return chiSquared(dataPoints, sigmas, m, c) / ndof;
}

int fitStraightLine(std::ostream& os, const std::string& dataFile, const std::string& errorFile) {
    std::vector<DataPoint> dataPoints = readDataPoints(dataFile);
    std::vector<DataPoint> errorPoints = readDataPoints(errorFile);
    if (errorPoints.size() != dataPoints.size()) {
        std::cerr << "Error: Number of errors does not match number of data points" << std::endl;
        return -1;
    }

    // The error file's second column holds the expected error on each y value
    std::vector<double> sigmas;
    for (const DataPoint& e : errorPoints) {
        sigmas.push_back(std::get<1>(e));
    }
    const double N = static_cast<double>(dataPoints.size());
    if (dataPoints.size() < 3) {
        std::cerr << "Error: Need at least 3 data points to fit a straight line and compute chi^2/NDOF" << std::endl;
        return -1;
    }

    // Sums needed for the least-squares normal equations
    double sumX = 0.0, sumY = 0.0, sumXY = 0.0, sumXX = 0.0;
    for (const DataPoint& p : dataPoints) {
        double x = std::get<0>(p);
        double y = std::get<1>(p);
        sumX += x;
        sumY += y;
        sumXY += x * y;
        sumXX += x * x;
    }

    double denom = N * sumXX - sumX * sumX;
    if (std::fabs(denom) < 1e-12) {
        std::cerr << "Error: All x values are identical, cannot fit a straight line" << std::endl;
        return -1;
    }

    double m = (N * sumXY - sumX * sumY) / denom;
    double c = (sumY - m * sumX) / N;

    // Build the equation string, e.g. "y = 0.5x + 1.2" or "y = 0.5x - 1.2"
    std::ostringstream eq;
    eq << "y = " << m << "x" << (c < 0 ? " - " : " + ") << std::fabs(c);
    std::string equation = eq.str();

    print(os, "Fitted line", equation);

    double chi2PerDOF = chiSquaredPerDOF(dataPoints, sigmas, m, c);
    print(os, "Chi-squared/NDOF", chi2PerDOF);
    return 0;
}

double recursivePower(double x, int n) {
    if (n == 0) {
        return 1.0;
    }
    if (n < 0) {
        return 1.0 / recursivePower(x, -n);
    }
    return x * recursivePower(x, n - 1);
}

int printPowers(std::ostream& os, const std::vector<DataPoint>& dataPoints) {
    for (std::size_t i = 0; i < dataPoints.size(); ++i) {
        double x = std::get<0>(dataPoints[i]);
        int exponent = static_cast<int>(std::lround(std::get<1>(dataPoints[i])));
        print(os, "Data Point " + std::to_string(i + 1) + " x^round(y)", recursivePower(x, exponent));
    }
    return 0;
}

bool saveOutput(const std::string& text, const std::string& filename) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error: Could not open output file " << filename << std::endl;
        return false;
    }
    out << text;
    return true;
}

bool saveOutput(const std::ostringstream& output, const std::string& filename) {
    return saveOutput(output.str(), filename);
}
