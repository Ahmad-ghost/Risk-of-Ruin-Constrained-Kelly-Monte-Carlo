#include<iostream>
#include<random>
using namespace std;

int main() {
	double avgwinrate = 0;
	double n = 0;
	double intbalance;
	cout << "Enter your balance$: ";
	cin >> intbalance;
	double balance;
	double risk;
	int w;
	int l;
	double avgbalance = 0;
	int totalrounds = 0;
	int pathlength;
	int k=0;

	std::random_device rd;
	std::mt19937 gen(rd());
	double winrate;
	cout << "Enter winrate (0-1): ";
	cin >> winrate;
	std::bernoulli_distribution dist(winrate);
	double ratio;
	cout << "Enter Reward to Risk ratio: ";
	cin >> ratio;

	//Kelly Criterion
	double kelly = winrate - ((1 - winrate) / ratio);
	cout<<"Initial Kelly risk: " << kelly * 100 << "%" << endl;
	cout << "Input number of trades: ";
	cin >> pathlength;


		//	cout << "Input Risk: ";
		//	cin >> risk;
		for (int i = 1;i <= 10000;i++) {
			int w = 0;
			int l = 0;
			balance = intbalance;
			risk = kelly * balance;
			if (risk < 0) {
				risk = 0;
				cout << "Negative edge. Process terminated" << endl;
				break;
			}
				// For Fixed risk:	risk would be calculated outiside the j loop;
				for (int j = 1;j <= pathlength;j++) {
					if (dist(gen)) {
						w = w + 1;
						balance = balance + risk * ratio;
					}
					else
					{
						l = l + 1;
						balance = balance - risk;
					}
					k = j;
					if (balance < 0)
						break;
				}
				if (balance > 0) {
					avgbalance = avgbalance + balance;
				}
				else {
					balance = 0;
					avgbalance = avgbalance + balance;
				}
				n = i;

		}
			avgbalance = (avgbalance / n);
			cout << "Average balance: " << avgbalance;

	return 0;
}