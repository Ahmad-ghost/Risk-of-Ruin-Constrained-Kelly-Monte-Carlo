#include<iostream>
#include<cmath>
#include<random>
using namespace std;

int main() {
	double avgwinrate = 0;
	double intbalance;
	cout << "Enter your balance$: ";
	cin >> intbalance;
	double balance;
	double risk;
	int w=0;
	int l=0;
	double avgbalance = 0;
	int totalrounds = 0;
	int pathlength;
	int k=0;
	double ror;
	double userror = 0;
	cout << "Input Risk of Ruin (Input 0.05 for 5%): ";
	cin >> userror;
	double bet;
	double newkelly;

	std::random_device rd;
	std::mt19937 gen(rd());
	double winrate;
	cout << "Enter winrate (0-1): ";
	cin >> winrate;
	std::bernoulli_distribution dist(winrate);
	double ratio;
	cout << "Enter Reward to Risk ratio: ";
	cin >> ratio;
	cout << "Input number of trades: ";
	cin >> pathlength;

	//Kelly Criterion
	double kelly = winrate - ((1 - winrate) / ratio);
	cout<<"Full Kelly risk: " << kelly * 100 << "%"<<'\n' << endl;
	
	//Risk of Ruin
	bet = kelly*intbalance;
	bet = intbalance / bet;
	//Updated the RoR for dynamic payoff ratio
	//normalizing the RoR numerator between 0 and 1
	double edge = (winrate * ratio) - (1 - winrate);
	ror = pow((1 - edge) / (1+edge), bet);
	cout <<"Risk of Ruin: "<< ror*100<<"%"<<'\n' << endl;
	if (ror <= userror) {
		newkelly = kelly;
		cout << "Entered Risk of Ruin is contained within Full Kelly" << endl;
		cout << endl;
	}
	else {
		edge = (winrate * ratio) - (1.0 - winrate);
		bet = (log(userror) / log((1 - edge) / (1+edge)));
		ror = pow ((1 - edge) / (1+edge), bet);
	//	cout << ror << endl;
		newkelly = (intbalance / bet);
		newkelly = (newkelly / intbalance);
		cout<<"Optimal kelly risk: " << newkelly*100 <<"%" <<'\n' << endl;
		cout<<"New Risk of Ruin: " << ror*100<<"%"<<'\n' << endl;
	}






		//	cout << "Input Risk: ";
		//	cin >> risk;
		for (int i = 1;i <= 10000;i++) {
			int w = 0;
			int l = 0;
			balance = intbalance;
			risk = newkelly * balance;
			if (risk < 0) {
				risk = 0;
				cout << "Negative edge. Process terminated" << endl;
				break;
			}
				// For dynamic risk:	risk would be calculated inside the j loop and adding a max loss threshold(otherwise the balance never reaches zero and results become asymptomatic);
				for (int j = 1;j <= pathlength;j++) {
				//	risk = newkelly * balance;
					if (dist(gen)) {
						w = w + 1;
						balance = balance + risk * ratio;
					}
					else
					{
						l = l + 1;
						balance = balance - risk;
					}
					if (balance < 0)
						break;
				}
				if (balance > 0) {
					avgbalance = avgbalance + balance;
				}
				else {
					balance <= 0;
					avgbalance = avgbalance + balance;
				}

		}
			avgbalance = (avgbalance / 10000);
			cout << "Optimal Kelly Based Average ending balance$: " << avgbalance << endl;

	return 0;
}