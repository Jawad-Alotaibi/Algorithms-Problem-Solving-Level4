#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"

using namespace std;

int main()
{
   
    DateLibrary::stDate date = MyInputLibrary::ReadFullDate();

    bool isValidDate = DateLibrary::IsValidDate(date);
    
    if(isValidDate)
    {
       cout << "Yes, Date is a valid date.\n";  
    }
    else
        cout << "No, Date is NOT valid date.\n";

    return 0;
}
