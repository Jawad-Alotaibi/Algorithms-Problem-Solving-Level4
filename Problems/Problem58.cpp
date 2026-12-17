#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;

int main()
{
    cout << "Enter Period 1: \n";       
    DateLibrary::stPeriod period1 = MyInputLibrary::ReadPeriod();


    cout << "Enter Period 2: \n";
    DateLibrary::stPeriod period2 = MyInputLibrary::ReadPeriod();
    

    bool isPeriodsOverLap = DateLibrary::IsOverLap(period1, period2);
    if (isPeriodsOverLap)
    {
        cout << "Yes, Periods Overlap";
    }
    else
        cout << "No, Periods Don't Overlap";
    

    cout << "\n";
    return 0;
}
