#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
using namespace std;

double calculateTax(double grossIncome);
double calculateTax(double grossIncome, double deductionRate);
double computeInterest(double principal, double annualRate, int years);
double computeInterest(double principal, double annualRate, int years, int compoundPerYear);
void printReport(double netIncome, double totalInterest);
void printReport(string userName, double grossIncome, double totalTax, double netIncome, double principal, double totalInterest);
double getPositiveInput(string promptMessage);

int main()
{
    string name;
    double grossIncome;
    double principal;
    double annualRate;
    int years;
    char customChoice;
    double customRate;
    double tax;
    double netIncome;
    int interestChoice;
    int compoundPerYear;
    double interestEarned;

    cout << fixed << setprecision(2);

    cout << "=====================================================" << endl;
    cout << "    MODULAR PERSONAL FINANCE CALCULATOR (C++)" << endl;
    cout << "=====================================================" << endl;
    cout << endl;

    cout << "Enter your full name: ";
    getline(cin, name);

    grossIncome = getPositiveInput("Enter Gross Annual Income ($): ");
    principal = getPositiveInput("Enter Initial Investment Principal ($): ");
    annualRate = getPositiveInput("Enter Expected Annual Rate (decimal, e.g. 0.07): ");
    years = static_cast<int>(getPositiveInput("Enter Investment Duration (years): "));

    cout << endl;
    cout << "Do you have a custom tax rate? (y/n): ";
    cin >> customChoice;

    if (customChoice == 'y' || customChoice == 'Y')
    {
        customRate = getPositiveInput("Enter your custom tax rate (e.g. 0.22): ");
        tax = calculateTax(grossIncome, customRate);
    }
    else
    {
        tax = calculateTax(grossIncome);
    }

    netIncome = grossIncome - tax;

    cout << endl;
    cout << "Select Interest Model:" << endl;
    cout << "  1. Simple Interest" << endl;
    cout << "  2. Compound Interest" << endl;
    cout << "Choice (1 or 2): ";
    cin >> interestChoice;

    while (interestChoice != 1 && interestChoice != 2)
    {
        cout << "Invalid choice. Choice (1 or 2): ";
        cin >> interestChoice;
    }

    if (interestChoice == 1)
    {
        interestEarned = computeInterest(principal, annualRate, years);
    }
    else
    {
        compoundPerYear = static_cast<int>(getPositiveInput("Enter compound frequency per year (e.g., 12 for monthly, 4 for quarterly): "));
        interestEarned = computeInterest(principal, annualRate, years, compoundPerYear);
    }

    cout << endl;
    printReport(netIncome, interestEarned);
    cout << endl;
    printReport(name, grossIncome, tax, netIncome, principal, interestEarned);

    return 0;
}

double calculateTax(double grossIncome)
{
    double baselineRate = 0.15;
    return grossIncome * baselineRate;
}

double calculateTax(double grossIncome, double deductionRate)
{
    return grossIncome * deductionRate;
}

double computeInterest(double principal, double annualRate, int years)
{
    return principal * annualRate * years;
}

double computeInterest(double principal, double annualRate, int years, int compoundPerYear)
{
    double totalAmount = principal * pow(1 + (annualRate / compoundPerYear), compoundPerYear * years);
    return totalAmount - principal;
}

void printReport(double netIncome, double totalInterest)
{
    cout << "-----------------------------------------------------" << endl;
    cout << "QUICK FINANCIAL SNAPSHOT" << endl;
    cout << "-----------------------------------------------------" << endl;
    cout << "Take-Home Net Income:  $" << netIncome << endl;
    cout << "Projected Interest:    $" << totalInterest << endl;
}

void printReport(string userName, double grossIncome, double totalTax, double netIncome, double principal, double totalInterest)
{
    cout << "=====================================================" << endl;
    cout << "DETAILED FINANCIAL STATEMENT FOR: " << userName << endl;
    cout << "=====================================================" << endl;
    cout << "Gross Annual Income:   $" << grossIncome << endl;
    cout << "Total Taxes Withheld:  $" << totalTax << endl;
    cout << "Take-Home Pay (Net):   $" << netIncome << endl;
    cout << "-----------------------------------------------------" << endl;
    cout << "Initial Investment:    $" << principal << endl;
    cout << "Interest Accrued:      $" << totalInterest << endl;
    cout << "Final Account Balance: $" << principal + totalInterest << endl;
    cout << "=====================================================" << endl;
}

double getPositiveInput(string promptMessage)
{
    double value;

    cout << promptMessage;
    cin >> value;

    while (value <= 0)
    {
        cout << "Value must be greater than zero. " << promptMessage;
        cin >> value;
    }

    return value;
}