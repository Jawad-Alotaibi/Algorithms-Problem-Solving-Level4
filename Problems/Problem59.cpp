#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;

int main()
{
    cout << "Enter Period 1: \n";       
    DateLibrary::stPeriod period = MyInputLibrary::ReadPeriod();

    short periodLength = DateLibrary::PeriodLength(period);
    cout << "Period Length is: " << periodLength << "\n";
    cout << "Period Length (Including End Date) is: " << DateLibrary::CalculatePeriodLength(period, true);
    

    cout << "\n";
    return 0;
}
