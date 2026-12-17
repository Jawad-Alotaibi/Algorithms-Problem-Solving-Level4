#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;

int main()
{
    cout << "Enter Period: \n";       
    DateLibrary::stPeriod period = MyInputLibrary::ReadPeriod();


    cout << "Enter Date to check: \n";
    DateLibrary::stDate dateToCheck = MyInputLibrary::ReadFullDate();
    

    bool isPeriodsOverLap = DateLibrary::IsDateInPeriod(period, dateToCheck);
    if (isPeriodsOverLap)
    {
        cout << "Yes, Date is within period\n";
    }
    else
        cout << "No, Date is not in the period\n";
    
    return 0;
}
