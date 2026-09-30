#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;


int main()
{
    cout << "Vacation Starts:\n";
   
     DateLibrary::stDate dateFrom  = MyInputLibrary::ReadFullDate();

     cout << "\nVacation Ends:\n";
     DateLibrary::stDate dateTo  = MyInputLibrary::ReadFullDate();


    string dayName = DateLibrary::DayName(DateLibrary::DayOrder(dateFrom));
        cout << "\nVacation From: " << dayName << ", "
            << dateFrom.day << "/" << dateFrom.month << "/" << dateFrom.year;

    dayName = DateLibrary::DayName(DateLibrary::DayOrder(dateTo));
        cout << "\nVacation To: " << dayName << ", "
            << dateTo.day << "/" << dateTo.month << "/" << dateTo.year;
     
     int vacationDays = DateLibrary::CalculateVacations(dateFrom, dateTo);
     cout << "\n\nActual Vacation Days is: " << vacationDays;

     
    cout << "\n";
    return 0;
}
