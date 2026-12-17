#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;


int main()
{
    cout << "Vacation Starts:\n";
   
     DateLibrary::stDate dateFrom = MyInputLibrary::ReadFullDate();
    
    short vacationDays  = MyInputLibrary::readNumber("please enter vacation days? ");
     
     DateLibrary::stDate returnDate = DateLibrary::CalculateVacationReturnDate(dateFrom, vacationDays);
     cout << "\n\nReturn Date: " << DateLibrary::DayName(DateLibrary::DayOrder(returnDate)) << ", " << returnDate.day
     << "/" << returnDate.month << "/" << returnDate.year;

    cout << "\n";
    return 0;
}
