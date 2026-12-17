#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;


int main()
{
    cout << "Enter Date1 Starts:\n";
    DateLibrary::stDate date1 = MyInputLibrary::ReadFullDate();

    cout << "Enter Date2 Starts:\n";
    DateLibrary::stDate date2 = MyInputLibrary::ReadFullDate();
    
    
     
   bool isDate1AfterDate2 = DateLibrary::CheckDate1AfterThanDate2(date1, date2);
   if (isDate1AfterDate2)
   {
     cout << "Yes, Date1 after Date2."; 
   }
   else
    cout << "No, Date1 is not after Date2."; 

    cout << "\n";
    return 0;
}
