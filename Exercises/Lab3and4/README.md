# Lab 3 and 4 (Assignment 2)

Author: [your name], 2026-12-09

## Contents

| File | Purpose |
|---|---|
| `FiniteFunctions.h/.cxx` | Base class: integral, plotting and Metropolis sampling (`sampleMetropolis`) |
| `TestFiniteFunctions.cxx` | Checks the integral of the default function against π/4 |
| `PlotMysteryData.cxx` | Plots the default function with the mystery data |
| `Distributions.h/.cxx` | `NormalFunction`, `CauchyLorentzFunction` and `CrystalBallFunction` |
| `TestDistributions.cxx` | Compares the three distributions with the data and samples from each |
| `EstimatePi.cxx` | Bonus: estimate π with the Metropolis algorithm |
| `Data/MysteryData20000.txt` | The data the distribution was identified from |
| `Makefile` | Builds `TestFiniteFunctions`, `TestDistributions` and `PlotMysteryData` |

## Requirements

- g++ with C++20 support.
- Boost (for `gnuplot-iostream.h`), installed with Homebrew: `brew install boost`.
  The Makefile expects it in `/opt/homebrew`. On Intel Macs, change `BREW` to `/usr/local` in the Makefile.
- gnuplot, for the plots: `brew install gnuplot`. Without it, the programs run but no PNG files are written.

## Compile and run

From this folder:

```
make                      # builds TestFiniteFunctions, TestDistributions and PlotMysteryData
./PlotMysteryData         # default function with the data
./TestDistributions       # the three distributions, their integrals, and sampled data
./TestFiniteFunctions     # integral check against π/4
```

Plots are written to `Outputs/png/`. `make clean` removes object files; `make cleantarget` removes the executables.

`EstimatePi` is built separately with `g++ -std=c++17 -O2 EstimatePi.cxx -o EstimatePi` and asks for a radius and a number of samples.

## Fixing the normalisation

`FiniteFunction::integrate()` was a placeholder that returned -99, so `scanFunction()` scaled the plotted curve by -1/99. It now uses the midpoint rule over the range. Check: ∫₀¹ 1/(1+x²) dx = 0.785398 against π/4 = 0.785398.

## Identifying the distribution

Each distribution was fitted by maximising the mean log-likelihood of the data, using the normalised density over [-7, 10]. A coarse grid search was followed by a finer search around the best region.

| Distribution | Best-fit parameters | Mean log-likelihood |
|---|---|---|
| Normal | μ = -1.95, σ = 1.14 | -1.5534 |
| Crystal Ball | x̄ = -1.95, σ = 1.15, α = 3, n = 4 | -1.5538 |
| Cauchy-Lorentz | x₀ = -2.0, γ = 0.7 | -1.5702 |

The normal and Crystal Ball fits are effectively equal. Both have the same mean and width as the data (sample mean -1.95, sample sd 1.14). The Cauchy-Lorentz has heavier tails than the data and fits worse.

The fits do not match the data's peak height. The data peaks at about 0.39, but the best normal peaks at 0.35. No function of the three types matches both the peak and the tails, so the data is probably drawn from a distribution that is more sharply peaked than any of these three. The best evidence available is that it is closest to a normal distribution with μ = -1.95 and σ = 1.14.

## Metropolis sampling

`sampleMetropolis()` is a single method in `FiniteFunction`, so it works for all three distributions. It follows the five steps in the assignment: a uniform starting point, a normal proposal, the acceptance ratio min(f(y)/f(x), 1), and an accept/reject step. Proposals outside the range count as zero density and are always rejected. The first 1,000 steps are discarded.

Effect of the proposal width (normal distribution, 100,000 samples):

| Proposal σ | Acceptance rate | Sample mean | Sample sd |
|---|---|---|---|
| 0.1 | 97% | -1.92 | 1.18 |
| 1.0 | 74% | -1.96 | 1.15 |
| 5.0 | 27% | -1.96 | 1.14 |

With σ = 0.1 almost every proposal is accepted, but the chain moves slowly, so neighbouring samples are strongly correlated. With σ = 5 most proposals are rejected and the chain sticks in place. σ = 1 gives a good balance and is the default in `TestDistributions.cxx`. The sampled mean and sd are close to the data's for every width tested, so the sampler itself is working. The width only changes how efficiently it explores.

## Bonus

`EstimatePi.cxx` estimates π with the Metropolis algorithm, targeting the uniform distribution over a square around the circle. It needs many samples to be accurate: the statistical error only shrinks with the square root of the number of samples, so 10 correct decimal places is not reachable this way. For example, 10⁸ plain random samples give an uncertainty of about 10⁻⁴, and the correlated Metropolis samples give a somewhat larger one.
