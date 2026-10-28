# Monte Carlo Kelly Criterion Projector (C++)

A lightweight quantitative simulation tool designed to project capital growth and trade path behaviors using the **Kelly Criterion**.

*Developed as a personal quantitative exploration project during my 1st semester of university.*

---

## 📌 Project Overview

The **Kelly Criterion** determines the optimal fraction of capital to risk on a positive-edge trade to maximize return over time. 

I built this initial C++ simulator to observe how probability distributions and reward-to-risk ratios affect the outcome over the provided number of bets across thousands of different paths. As a 1st-semester student exploring quantitative finance, this repository combines probability theory, C++ standard random distribution libraries (`<random>`), and Monte Carlo simulations.

---

## 💻 Current Features (v1.0 Baseline)

* **Flexible Parameters:** Accepts starting capital, win rate (0-1), payoff ratio, and path length[cite: 1, 2,..].
* **Monte Carlo Engine:** Runs 10,000 independent trade paths using `std::bernoulli_distribution` and `std::mt19937`.
* **Fixed Position Risk:** Calculates path risk based on initial capital edge.
* **Path Tracking:** Computes mean terminal balance across completed paths[cite: 1, 2].

---

## 🛠️ Build & Run

### Visual Studio
1. Open `Project.sln` in Visual Studio[cite: 1].
2. Press `Ctrl + F5` to run without debugging.

### Command Line / Terminal
```bash
g++ -O2 Project.cpp -o kelly_sim
./kelly_sim