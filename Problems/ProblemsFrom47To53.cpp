#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;
// using namespace DateLibrary;

int main()
{
    DateLibrary::stDate date = DateLibrary::GetSystemDate();
    short dayOrder = DateLibrary::DayOrder(date.year, date.month, date.day);
    // string dayName = DateLibrary::DayName(dayOrder);
    string dayName = "Sunday";

    cout << "Today is " << dayName << " , " << date.year << "/" << date.month << "/" << date.day << endl << endl;

    cout << "Is it End of Week?\n";
    bool isEndOfWeek = DateLibrary::isEndOfWeek(date);
    
    if (isEndOfWeek)
    {
        cout << "Yes it is end Of Week.\n"; 
    }
    else
        cout << "No it is Not end Of Week.\n";

     bool isWeekend = DateLibrary::isWeekend(date);

    if (isWeekend)
    {
        cout << "Yes it is a  Week end.\n"; 
    }
    else
        cout << "No it is Not a Week end.\n";


    bool isBusniessDay = DateLibrary::isBusinessDay(date);

    if (isBusniessDay)
    {
        cout << "Yes it is a  Busniess day.\n"; 
    }
    else
        cout << "No it is Not a Busniess day.\n";


        cout << "\n\nDays until end of week : "
    << DateLibrary::DaysUntilTheEndOfWeek(date) << " Day(s).\n";
   // ---------------------
  
    cout << "\nDays until end of month : "
    << DaysUntilTheEndOfMonth(date) << " Day(s).\n";
    //---------------------
    cout << "\nDays until end of year : "
    << DaysUntilTheEndOfYear(date) << " Day(s).\n";
    
    
    return 0;
}