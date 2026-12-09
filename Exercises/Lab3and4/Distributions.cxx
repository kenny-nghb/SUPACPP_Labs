// Distributions.cxx
// Author: [your name]
// Date: 2026-12-09
// Implementations of the Normal, Cauchy-Lorentz and Crystal Ball distributions.

#include "Distributions.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

// ---------------------------------------------------------------------------
// Normal
// ---------------------------------------------------------------------------
NormalFunction::NormalFunction(double range_min, double range_max, std::string outfile,
                               double mu, double sigma)
    : FiniteFunction(range_min, range_max, outfile), m_mu(mu), m_sigma(sigma) {
  if (sigma <= 0) {
    throw std::invalid_argument("NormalFunction: sigma must be positive");
  }

}

double NormalFunction::callFunction(double x) {
  // f(x) = 1/(sigma sqrt(2 pi)) exp(-1/2 ((x-mu)/sigma)^2)
  double t = (x - m_mu) / m_sigma;
  return std::exp(-0.5 * t * t) / (m_sigma * std::sqrt(2.0 * M_PI));
}

void NormalFunction::printInfo() {
  FiniteFunction::printInfo();
  std::cout << "mu: " << m_mu << std::endl;
  std::cout << "sigma: " << m_sigma << std::endl;
}

// ---------------------------------------------------------------------------
// Cauchy-Lorentz
// ---------------------------------------------------------------------------
CauchyLorentzFunction::CauchyLorentzFunction(double range_min, double range_max, std::string outfile,
                                             double x0, double gamma)
    : FiniteFunction(range_min, range_max, outfile), m_x0(x0), m_gamma(gamma) {
  if (gamma <= 0) {
    throw std::invalid_argument("CauchyLorentzFunction: gamma must be positive");
  }
}

double CauchyLorentzFunction::callFunction(double x) {
  double t = (x - m_x0) / m_gamma;
  return 1.0 / (M_PI * m_gamma * (1.0 + t * t));
}

void CauchyLorentzFunction::printInfo() {
  FiniteFunction::printInfo();
  std::cout << "x0: " << m_x0 << std::endl;
  std::cout << "gamma: " << m_gamma << std::endl;
}

// ---------------------------------------------------------------------------
// Crystal Ball
// ---------------------------------------------------------------------------
CrystalBallFunction::CrystalBallFunction(double range_min, double range_max, std::string outfile,
                                         double xbar, double sigma, double alpha, double n)
    : FiniteFunction(range_min, range_max, outfile),
      m_xbar(xbar), m_sigma(sigma), m_alpha(alpha), m_n(n) {
  if (sigma <= 0) {
    throw std::invalid_argument("CrystalBallFunction: sigma must be positive");
  }
  if (n <= 1) {
    throw std::invalid_argument("CrystalBallFunction: n must be greater than 1");
  }
  if (alpha == 0) {
    throw std::invalid_argument("CrystalBallFunction: alpha must be non-zero");
  }

  // Constants from the definition (alpha enters through |alpha|)
  double a = std::fabs(alpha);
  m_A = std::pow(n / a, n) * std::exp(-a * a / 2.0);
  m_B = n / a - a;
  m_C = (n / a) * (1.0 / (n - 1.0)) * std::exp(-a * a / 2.0);
  m_D = std::sqrt(M_PI / 2.0) * (1.0 + std::erf(a / std::sqrt(2.0)));
  m_N = 1.0 / (sigma * (m_C + m_D));
}

double CrystalBallFunction::callFunction(double x) {
  double t = (x - m_xbar) / m_sigma;
  double a = std::fabs(m_alpha);
  if (t > -a) {
    return m_N * std::exp(-t * t / 2.0);
  }
  return m_N * m_A * std::pow(m_B - t, -m_n);
}

void CrystalBallFunction::printInfo() {
  FiniteFunction::printInfo();
  std::cout << "xbar: " << m_xbar << std::endl;
  std::cout << "sigma: " << m_sigma << std::endl;
  std::cout << "alpha: " << m_alpha << std::endl;
  std::cout << "n: " << m_n << std::endl;
  std::cout << "N: " << m_N << ", A: " << m_A << ", B: " << m_B
            << ", C: " << m_C << ", D: " << m_D << std::endl;
}
