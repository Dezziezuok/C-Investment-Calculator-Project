#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double futureValue(double P, double A, double r, int years, bool monthly) {
    // P = starting amount
    // A = contribution (annual or monthly depending on 'monthly')
    // r = annual return rate (as decimal)
    // years = investment length
    // monthly = whether contributions are monthly (true) or annual (false)

    int n = monthly ? 12 : 1;         
    double i = r / n;                
    int N = years * n;               

    return P * pow(1 + i, N) + A * ((pow(1 + i, N) - 1) / i);
}

int main() {
    cout << fixed << setprecision(2);

    while (true) {
        int choice;
        cout << "\n==== Investment Calculator ====\n";
        cout << "1. Time to reach goal\n";
        cout << "2. Contribution required\n";
        cout << "3. Return rate required\n";
        cout << "4. Future value in X years\n";
        cout << "5. Exit\n";
        cout << "Select an option: ";
        cin >> choice;

        double goal, start, rate, contrib;
        int years;
        bool monthly;

        if (choice == 5) {
            cout << "Exiting... Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1: {
                cout << "Enter starting amount: ";
                cin >> start;
                cout << "Enter expected contribution (enter 0 if none): ";
                cin >> contrib;
                cout << "Is contribution monthly? (1 = yes, 0 = no): ";
                cin >> monthly;
                cout << "Enter expected annual return rate (%): ";
                cin >> rate;
                cout << "Enter goal amount: ";
                cin >> goal;

                rate /= 100.0;
                int years = 0;
                double balance = start;

                while (balance < goal && years < 1000) {
                    years++;
                    balance = futureValue(start, contrib, rate, years, monthly);
                }

                if (years >= 100)
                    cout << "Goal not reachable within 100 years.\n";
                else
                    cout << "It will take about " << years << " years to reach your goal.\n";
                break;
            }

            case 2: {
                cout << "Enter starting amount: ";
                cin >> start;
                cout << "Enter annual return rate (%): ";
                cin >> rate;
                cout << "Enter number of years: ";
                cin >> years;
                cout << "Enter goal amount: ";
                cin >> goal;

                rate /= 100.0;
                int n = monthly ? 12 : 1;
                double i = rate / n;
                int N = years * n;

                // A = (FV - P*(1+i)^N) * i / ((1+i)^N - 1)
                double A = (goal - start * pow(1 + i, N)) * i / (pow(1 + i, N) - 1);

                cout << "You need to contribute about " << A;
                cout << (monthly ? " per month.\n" : " per year.\n");
                break;
            }

            case 3: {
                cout << "Enter starting amount: ";
                cin >> start;
                cout << "Enter expected contribution (enter 0 if none): ";
                cin >> contrib;
                cout << "Is contribution monthly? (1 = yes, 0 = no): ";
                cin >> monthly;
                cout << "Enter number of years: ";
                cin >> years;
                cout << "Enter goal amount: ";
                cin >> goal;

                int n = monthly ? 12 : 1;
                int N = years * n;

                double low = 0.0, high = 1.0, mid;
                double fv;

                while (high - low > 1e-6) {
                    mid = (low + high) / 2.0;
                    fv = futureValue(start, contrib, mid, years, monthly);
                    if (fv < goal) low = mid;
                    else high = mid;
                }

                cout << "Required annual return rate: " << mid * 100 << "%\n";
                break;
            }

            case 4: {
                cout << "Enter starting amount: ";
                cin >> start;
                cout << "Enter expected contribution (enter 0 if none): ";
                cin >> contrib;
                cout << "Is contribution monthly? (1 = yes, 0 = no): ";
                cin >> monthly;
                cout << "Enter expected annual return rate (%): ";
                cin >> rate;
                cout << "Enter number of years: ";
                cin >> years;

                rate /= 100.0;
                double finalValue = futureValue(start, contrib, rate, years, monthly);

                cout << "After " << years << " years, your investment will grow to: $" << finalValue << "\n";
                break;
            }

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
