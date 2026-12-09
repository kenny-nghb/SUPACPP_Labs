// Distributions.h
// Author: [your name]
// Date: 2026-12-09
// Normal, Cauchy-Lorentz and Crystal Ball distributions as subclasses of FiniteFunction.
#pragma once
#include <string>
#include "FiniteFunctions.h"

// Normal (Gaussian) distribution:
//   f(x) = 1/(sigma sqrt(2 pi)) exp(-1/2 ((x-mu)/sigma)^2)
class NormalFunction : public FiniteFunction {
public:
  NormalFunction(double range_min, double range_max, std::string outfile, double mu, double sigma);
  double callFunction(double x) override;
  void printInfo() override;

private:
  double m_mu;
  double m_sigma;
};

// Cauchy-Lorentz distribution (gamma > 0):
//   f(x) = 1/(pi gamma [1 + ((x-x0)/gamma)^2])
class CauchyLorentzFunction : public FiniteFunction {
public:
  CauchyLorentzFunction(double range_min, double range_max, std::string outfile, double x0, double gamma);
  double callFunction(double x) override;
  void printInfo() override;

private:
  double m_x0;
  double m_gamma;
};

// Crystal Ball distribution (n > 1, alpha > 0):
//   Gaussian core for (x-xbar)/sigma > -alpha, power-law tail below that.
class CrystalBallFunction : public FiniteFunction {
public:
  CrystalBallFunction(double range_min, double range_max, std::string outfile,
                      double xbar, double sigma, double alpha, double n);
  double callFunction(double x) override;
  void printInfo() override;

private:
  double m_xbar;
  double m_sigma;
  double m_alpha;
  double m_n;
  // Constants from the normalisation (computed once in the constructor)
  double m_A;
  double m_B;
  double m_C;
  double m_D;
  double m_N;
};
