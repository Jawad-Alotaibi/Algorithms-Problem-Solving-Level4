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
    

    int overlapDays = DateLibrary::CountOverLapDays(period1, period2);
    cout << "Overlap Days Count is: " << overlapDays;
    cout << "\n";

    return 0;
}
