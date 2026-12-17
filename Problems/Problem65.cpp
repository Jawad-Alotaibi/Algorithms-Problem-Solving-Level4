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
    cout << DateLibrary::FormatDate(dateStruct) << "\n";

     cout << "\n";
    cout << DateLibrary::FormatDate(dateStruct, "yyyy/dd/mm") << "\n";

     cout << "\n";
    cout << DateLibrary::FormatDate(dateStruct, "mm/dd/yyyy") << "\n";

     cout << "\n";
    cout << DateLibrary::FormatDate(dateStruct, "mm-dd-yyyy") << "\n";

     cout << "\n";
    cout << DateLibrary::FormatDate(dateStruct, "dd-mm-yyyy") << "\n";

     cout << "\n";
    cout << DateLibrary::FormatDate(dateStruct, "Day:dd, Month:mm, Year:yyyy") << "\n";
    cout << "\n";

    return 0;
}
