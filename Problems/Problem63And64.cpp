#include <iostream>
#include "HeaderFiles/DateLibrary.h"
#include "HeaderFiles/MyInputLibrary.h"
#include "HeaderFiles/MyOutputLibrary.h"

using namespace std;

int main()
{
   
    string dateString = MyInputLibrary::readString("Please Enter Date dd/mm/yyyy? ");
    DateLibrary::stDate dateStruct =  DateLibrary::StringToDate(dateString);

    cout << "\n";
    MyOutputLibrary::PrintDate(dateStruct);
    cout << "\n";

    return 0;
}
