// TestDistributions.cxx
// Author: [your name]
// Date: 2026-12-09
// Compares the Normal, Cauchy-Lorentz and Crystal Ball distributions with the mystery data,
// and samples pseudo-data from each with the Metropolis algorithm.

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Distributions.h"

// Test program: compares the three distributions with the mystery data.
// Change the parameters below to try to match the data, then rebuild and run.
// Each plot is written when its object goes out of scope at the end of main.
int main() {
  // ----- Read the mystery data (one value per line) -----
  std::string datafile = "Data/MysteryData20000.txt";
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

  // ----- Settings -----
  const double rangeMin = -7.0;    // covers the data (roughly -6.4 to 9.9)
  const double rangeMax = 10.0;
  const int nDivisions = 10000;    // sampling points for the integral
  const int nBins = 200;           // histogram bins for the data
  const double proposalWidth = 1.0; // width of the Metropolis proposal distribution

  // ----- Parameters -----
  // Best fits found by maximising the mean log-likelihood of the data (sample mean -1.95, sd 1.14).
  // Normal and Crystal Ball fit equally well (the Crystal Ball's best fit has a very small tail);
  // Cauchy-Lorentz fits worse because its tails are too heavy.
  NormalFunction normal(rangeMin, rangeMax, "normal_vs_mystery_data",
                        /*mu=*/-1.95, /*sigma=*/1.14);
  CauchyLorentzFunction cauchy(rangeMin, rangeMax, "cauchy_vs_mystery_data",
                               /*x0=*/-2.0, /*gamma=*/0.7);
  CrystalBallFunction crystal(rangeMin, rangeMax, "crystalball_vs_mystery_data",
                              /*xbar=*/-1.95, /*sigma=*/1.15, /*alpha=*/3.0, /*n=*/4.0);

  FiniteFunction* functions[] = {&normal, &cauchy, &crystal};
  for (FiniteFunction* f : functions) {
    f->integral(nDivisions);  // normalises the function over the range
    std::cout << "\n=============================" << std::endl;
    f->printInfo();
    f->plotFunction();
    f->plotData(points, nBins, true);

    // Pseudo-data sampled from the function with the Metropolis algorithm
    std::vector<double> sampled = f->sampleMetropolis(static_cast<int>(points.size()), proposalWidth);
    f->plotData(sampled, nBins, false);
  }

  return 0;
}
