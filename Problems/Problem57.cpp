#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;

int main()
{
    cout << "Enter Date1:\n";
    DateLibrary::stDate date1 = MyInputLibrary::ReadFullDate();

    cout << "Enter Date2:\n";
    DateLibrary::stDate date2 = MyInputLibrary::ReadFullDate();

    DateLibrary::enCompareCases resultOfCompareDates = DateLibrary::CompareDates(date1, date2);

    cout << "Compare Result = " << (int)resultOfCompareDates;

    cout << "\n";
    return 0;
}
