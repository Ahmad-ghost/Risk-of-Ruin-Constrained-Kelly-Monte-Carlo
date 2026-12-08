# Risk-of-Ruin-Constrained Kelly Monte Carlo (C++)

A quantitative simulation tool designed to find the optimal risk size using Risk of Ruin integrated Kelly criterion to project the average ending balance. 

*Developed as a personal quantitative exploration project during my 1st semester of university.*

---

## 🧮 Core Mathematics

### 1. Kelly Criterion

The optimal growth fraction for an symmetric and asymmetric payout strategy is calculated via:
	kelly = winrate - ((1 - winrate) / ratio)
	where ratio is Reward/Risk.

### 2. Risk of Ruin

The script uses a uses the following Risk of Ruin formula to constrain the kelly and calculate optimized risk involving variable payoff ratio as:
edge = (winrate * win ratio) - (1 - winrate);
RoR = [(1 - edge) / (1+edge)]^risk units;
where risk units are defined as bet variable in the script

### 3. Stochastic Modeling (Monte Carlo)
If the analytical model predicts a Risk of Ruin >5%, the algorithm down-scales Full Kelly to a constrained risk-adjusted fraction. 
It then executes 10,000 parallel stochastic paths using `std::bernoulli_distribution` to output expected  capital distributions.


## 📌 Project Overview

The **Kelly Criterion** determines the optimal fraction of capital to risk on a positive-edge trade to maximize return over time. 
The Kelly formula determines the absolute maximum growth bet size by integrating both the win rate and the payoff ratio.
The Risk of Ruin formula takes that exact same win rate and payoff ratio (via the edge variable), calculates the risk curve, and scales Kelly down only if that risk exceeds the safety risk threshold.

I built this C++ simulator to observe how different risk profiles with the same parameters affect the outcome over the provided number of bets across thousands of different paths. As a 1st-semester student exploring quantitative finance, this repository combines probability theory, C++ standard random distribution libraries (`<random>`), and Monte Carlo simulations.

---

## 💻 Current Features (v2.0 Baseline)

* **Flexible Parameters:** Accepts starting capital, win rate (0-1),Desired Risk of Ruin, payoff ratio, and path length.
* **Monte Carlo Engine:** Runs 10,000 independent trade paths using `std::bernoulli_distribution` and `std::mt19937`.
* **Fixed Position Risk:** Calculates path risk based on the risk optimization parameters.
* **Path Tracking:** Computes mean terminal balance across completed paths.

---

## 🛠️ Build & Run

### Visual Studio
1. Open `Project.sln` in Visual Studio[cite: 1].
2. Press `Ctrl + F5` to run without debugging.

### Command Line / Terminal
```bash
g++ -O2 Project.cpp -o kelly_sim
./kelly_sim