#ifndef CUSTOM_FUNCTIONS_H
#define CUSTOM_FUNCTIONS_H

#include <ostream>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

// Each data point is (x, y, magnitude)
using DataPoint = std::tuple<double, double, double>;

// Magnitude (distance from origin) of the vector (a, b)
double vec_mag(double a, double b);

// Read "x,y" pairs from a file, storing x, y and their magnitude
std::vector<DataPoint> readDataPoints(const std::string& filename);

// Write a labelled item to os as "label: value".
// Overloads handle each type that gets printed.
void print(std::ostream& os, const std::string& label, double value);
void print(std::ostream& os, const std::string& label, const DataPoint& point);  // value shown as (x, y)
void print(std::ostream& os, const std::string& label, const std::string& text);

// Write the first n data points (or the first 5 if n is too large) to os
int printNDataPoints(std::ostream& os, const std::vector<DataPoint>& dataPoints, int n);

// Write the magnitude of every data point to os
int printMagnitudes(std::ostream& os, const std::vector<DataPoint>& dataPoints);

// chi-squared for the line y = mx + c. sigmas[i] is the expected error on dataPoints[i]'s y value.
double chiSquared(const std::vector<DataPoint>& dataPoints, const std::vector<double>& sigmas, double m, double c);

// chi-squared per degree of freedom, NDOF = N - 2 (two fitted parameters, m and c).
double chiSquaredPerDOF(const std::vector<DataPoint>& dataPoints, const std::vector<double>& sigmas, double m, double c);

// Least-squares straight-line fit y = mx + c to the (x, y) points in dataFile, with the
// expected y error for each point read from errorFile. The fit and chi-squared/NDOF are
// written to os.
int fitStraightLine(std::ostream& os, const std::string& dataFile, const std::string& errorFile);

// x raised to the integer power n, computed recursively (no pow, loops or logarithms)
double recursivePower(double x, int n);

// For each data point, write x^round(y) with y rounded to the nearest whole number to os
int printPowers(std::ostream& os, const std::vector<DataPoint>& dataPoints);

// Save output text to filename. Returns false if the file could not be written.
bool saveOutput(const std::string& text, const std::string& filename);

// Save the contents of a captured output stream to filename.
bool saveOutput(const std::ostringstream& output, const std::string& filename);

#endif
