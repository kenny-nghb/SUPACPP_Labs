#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

// Estimate pi with the Metropolis algorithm.
//
// The target distribution is uniform over the square of side 2r centred on the origin
// (the target is 1 inside the square and 0 outside). The Metropolis chain samples points
// from this square. The circle of radius r covers pi/4 of the square, so the fraction of
// sampled points inside the circle estimates pi/4, giving pi = 4 * fraction.
//
// Unlike plain Monte Carlo, the samples are correlated (each one depends on the last), so the
// uncertainty is estimated with batch means rather than the simple binomial formula.

// Keep asking until the user enters a number greater than zero.
// Returns false if the input ends (e.g. Ctrl-D).
template <typename T>
bool readPositive(const std::string& prompt, T& value) {
  while (true) {
    std::cout << prompt;
    if (std::cin >> value) {
      if (value > 0) {
        return true;
      }
      std::cout << "Please enter a number greater than zero." << std::endl;
    } else {
      if (std::cin.eof()) {
        return false;
      }
      std::cout << "That is not a valid number, please try again." << std::endl;
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
  }
}

// Target function: uniform (value 1) inside the square, zero outside
double target(double x, double y, double radius) {
  return (std::fabs(x) <= radius && std::fabs(y) <= radius) ? 1.0 : 0.0;
}

int main() {
  double radius = 0;
  long long nRandom = 0;

  std::cout << "Estimate pi with the Metropolis algorithm." << std::endl;
  if (!readPositive("Enter the radius: ", radius)) {
    return 1;
  }
  if (!readPositive("Enter the number of samples: ", nRandom)) {
    return 1;
  }
  if (nRandom < 2) {
    std::cerr << "Error: at least 2 samples are needed to estimate the uncertainty" << std::endl;
    return 1;
  }

  // Proposal width: a fraction of the radius, so the walk can cross the square in reasonable steps
  const double proposalWidth = 0.5 * radius;
  const long long nBurnIn = 1000;     // steps discarded before sampling starts
  const int nBatches = static_cast<int>(std::min<long long>(100, nRandom));

  std::random_device rd;
  std::mt19937_64 gen(rd());
  std::uniform_real_distribution<double> uniformStart(-radius, radius);
  std::normal_distribution<double> proposal(0.0, proposalWidth);
  std::uniform_real_distribution<double> uniform01(0.0, 1.0);

  // Start the chain at a random point inside the square
  double x = uniformStart(gen);
  double y = uniformStart(gen);
  long long accepted = 0;
  long long steps = 0;

  // One Metropolis step: propose a move, accept it with probability min(target(new)/target(old), 1)
  auto metropolisStep = [&]() {
    double newX = x + proposal(gen);
    double newY = y + proposal(gen);
    double oldTarget = target(x, y, radius);
    double newTarget = target(newX, newY, radius);
    double A = std::min(newTarget / oldTarget, 1.0);
    double T = uniform01(gen);
    if (T < A) {
      x = newX;
      y = newY;
      accepted++;
    }
    steps++;
  };

  for (long long i = 0; i < nBurnIn; ++i) {
    metropolisStep();
  }
  accepted = 0;
  steps = 0;

  // Record the fraction inside the circle for each batch of samples
  std::vector<double> batchFraction(nBatches, 0.0);
  std::vector<long long> batchCount(nBatches, 0);
  long long inside = 0;
  for (long long i = 0; i < nRandom; ++i) {
    metropolisStep();
    bool isInside = (x * x + y * y <= radius * radius);
    if (isInside) {
      inside++;
    }
    int batch = static_cast<int>(i * nBatches / nRandom);
    batchCount[batch]++;
    if (isInside) {
      batchFraction[batch] += 1.0;
    }
  }

  double fraction = static_cast<double>(inside) / nRandom;
  double piEstimate = 4.0 * fraction;

  // Batch means: scatter of the batch estimates gives the uncertainty on the mean fraction
  double meanOfBatches = 0.0;
  std::vector<double> batchMeans(nBatches, 0.0);
  for (int b = 0; b < nBatches; ++b) {
    batchMeans[b] = batchFraction[b] / batchCount[b];
    meanOfBatches += batchMeans[b];
  }
  meanOfBatches /= nBatches;
  double variance = 0.0;
  for (int b = 0; b < nBatches; ++b) {
    variance += (batchMeans[b] - meanOfBatches) * (batchMeans[b] - meanOfBatches);
  }
  variance /= (nBatches - 1);
  double piError = 4.0 * std::sqrt(variance / nBatches);

  double acceptanceRate = static_cast<double>(accepted) / steps;

  std::cout << "\nRadius: " << radius << ", samples: " << nRandom
            << ", proposal width: " << proposalWidth << std::endl;
  std::cout << std::fixed << std::setprecision(10);
  std::cout << "Estimate of pi: " << piEstimate << std::endl;
  std::cout << std::scientific << std::setprecision(2);
  std::cout << "Statistical uncertainty (1 sigma, batch means): " << piError << std::endl;
  std::cout << "Difference from M_PI: " << std::fabs(piEstimate - M_PI) << std::endl;
  std::cout << std::fixed << std::setprecision(3);
  std::cout << "Acceptance rate: " << acceptanceRate << std::endl;
  return 0;
}
