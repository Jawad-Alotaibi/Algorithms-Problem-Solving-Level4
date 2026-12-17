#include <iostream>
#include "../HeaderFiles/MyInputLibrary.h"
#include "../HeaderFiles/BankLibrary.h"
#include <string>
#include <fstream>
#include <cctype> // Required for std::toupper

struct stClient
{
    string accountNumber;
    string pinCode;
    string name;
    string phone;
    double accountBalance;
    bool markForDelete = false;
};

struct stUser
{
    string username;
    string password;
    int permissions;
    bool MarkForDelete = false;
};

enum enMainMenuOptions
{
    ShowClientList = 1,
    AddNewClient = 2,
    DeleteClient = 3,
    UpdateClient = 4,
    FindClient = 5,
    Transaction = 6,
    ManageUsers = 7,
    Logout = 8
};

enum enTransactionsOptions
{
    Deposit = 1,
    Withdraw = 2,
    TotalBalances = 3,
    MainMenu = 4,
};

enum enUserManagementOptions
{
    ListUsers = 1,
    AddUser = 2,
    DeleteUsers = 3,
    UpdateUsers = 4,
    FindUsers = 5,
    UserManagementMainMenu = 6
};

enum enUsersMenuPermissions
{
    pAll = -1,
    PListClients = 1,
    pAddNewClients = 2,
    pDeleteClient = 4,
    pUpdateClient = 8,
    pFindClient = 16,
    pTransactions = 32,
    pManageUsers = 64,
};

void printMenuScreen();
void showTransactionScreen();
void LoginScreen();
void showUsersManagementScreen();
bool CheckPermissions(enUsersMenuPermissions requiredPermission);
void AccessDenied();
vector<stUser> LoadUsersFromFile(string fileName);
//  const string FILENAME = "clients.txt";
const string UsersFileName = "users.txt";
stUser currentUser;

using namespace std;

stClient convertLineToRecord(string line, string delm = "#//#")
{
    stClient client; // declare a structure

    vector<string> vClientData = splitString(line, delm);

    // Validate that we have all required fields
    if (vClientData.size() < 5)
    {
        // Return empty client if line is malformed
        client.accountNumber = "";
        client.pinCode = "";
        client.name = "";
        client.phone = "";
        client.accountBalance = 0;
        return client;
    }

    client.accountNumber = vClientData[0];
    client.pinCode = vClientData[1];
    client.name = vClientData[2];
    client.phone = vClientData[3];

    try
    {
        client.accountBalance = stod(vClientData[4]); // string to double conversion function in c++ called stod
    }
    catch (const invalid_argument &e)
    {
        client.accountBalance = 0;
    }

    return client;
}
vector<stClient> loadClientDataFromFile(string FileName)
{
    fstream file;

    string line = "";
    vector<stClient> vClients;

    file.open(FileName, ios::in);

    if (file.is_open())
    {
        while (getline(file, line))
        {
            vClients.push_back(convertLineToRecord(line));
        }

        file.close();
    }

    return vClients;
}

bool checkAccountNumberExsist(string accountNumber, string fileName)
{
    vector<stClient> vClients = loadClientDataFromFile(fileName);
    for (stClient &c : vClients)
    {
        if (accountNumber == c.accountNumber)
        {
            return true;
        }
    }
    return false;
}

stClient readNewClient()
{
    stClient client;

    cout << "Enter Account Number? ";
    getline(cin >> ws, client.accountNumber); // cleans leftover '\n', then reads, then consumes '\n'  → buffer clean
    while (checkAccountNumberExsist(client.accountNumber, FILENAME))
    {
        cout << "\nClient with Account Number (" << client.accountNumber << ") is already exsist!" << endl;

        cout << "Enter Account Number? ";
        getline(cin >> ws, client.accountNumber); // cleans leftover '\n', then reads, then consumes '\n'  → buffer clean
    }
    cout << "Enter PinCode? ";
    getline(cin, client.pinCode); // reads, then consumes '\n' → buffer clean

    cout << "Enter Name? ";
    getline(cin, client.name); // reads, then consumes '\n' → buffer clean

    cout << "Enter Phone? ";
    getline(cin, client.phone); // reads, then consumes '\n' → buffer clean

    cout << "Enter Account Balance? ";
    cin >> client.accountBalance; // reads value, leaves '\n' ⚠️

    return client;
}
stClient changeClientRecord(string accountNumber)
{
    stClient client;
    client.accountNumber = accountNumber;

    cout << "Enter PinCode? ";
    getline(cin >> ws, client.pinCode); // reads, then consumes '\n' → buffer clean

    cout << "Enter Name? ";
    getline(cin, client.name); // reads, then consumes '\n' → buffer clean

    cout << "Enter Phone? ";
    getline(cin, client.phone); // reads, then consumes '\n' → buffer clean

    cout << "Enter Account Balance? ";
    cin >> client.accountBalance; // reads value, leaves '\n' ⚠️

    return client;
}

string convertRecordToLine(stClient clientData, string delm = "#//#")
{
    return (string)clientData.accountNumber + delm + clientData.pinCode + delm +
           clientData.name + delm + clientData.phone + delm + to_string(clientData.accountBalance);
}

void printClientCard(stClient client)
{
    int width = 18; // Adjust this number based on your longest label

    cout << endl
         << "The following are client details" << endl
         << endl;
    cout << left << setw(width) << "Account Number:" << client.accountNumber << endl;
    cout << left << setw(width) << "Pin Code:" << client.pinCode << endl;
    cout << left << setw(width) << "Name:" << client.name << endl;
    cout << left << setw(width) << "Phone:" << client.phone << endl;
    cout << left << setw(width) << "Account Balance:" << client.accountBalance << endl;
}

void addClientToFile(string fileName, string line)
{
    fstream file;
    file.open(FILENAME, ios::out | ios::app);

    if (file.is_open())
    {
        file << line << endl;
    }
    file.close();
}

void addNewClient()
{
    stClient client;
    client = readNewClient();
    addClientToFile(FILENAME, convertRecordToLine(client));
}
void addClients()
{
    char wannaAddUser = 'y';

    do
    {
        addNewClient();
        cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
        cin >> wannaAddUser;
    } while (toupper(wannaAddUser) == 'Y');
}

void printAllClientsHeader(int clientsNumber)
{
    cout << "________________________________________________________________________________________" << endl;
    cout << "\t\tClients list (" << clientsNumber << ") Client(s)." << endl;
    cout << "________________________________________________________________________________________" << endl;
}

void printTotalBalancesHeader(int clientsNumber)
{
    cout << "________________________________________________________________________________________" << endl;
    cout << "\t\tBalances list (" << clientsNumber << ") Client(s)." << endl;
    cout << "________________________________________________________________________________________" << endl;
}

void printClientRecord(stClient client)
{
    cout << "| " << left << setw(10) << client.accountNumber;
    cout << "| " << left << setw(10) << client.pinCode;
    cout << "| " << left << setw(40) << client.name;
    cout << "| " << left << setw(10) << client.phone;
    cout << "| " << left << setw(10) << client.accountBalance;
}

void printTotalBalanceRecord(stClient client)
{
    cout << "| " << left << setw(10) << client.accountNumber;
    cout << "| " << left << setw(40) << client.name;
    cout << "| " << left << setw(10) << client.accountBalance;
}
void printClientsDetails(vector<stClient> clients)
{

    cout << "| Account Number";
    cout << " | Pin Code";
    cout << left << setw(40) << " | Client Name";
    cout << left << setw(10) << " | Phone";
    cout << left << setw(10) << " | Balance";
    cout << endl
         << "________________________________________________________________________________________" << endl;

    for (stClient &client : clients)
    {
        printClientRecord(client);
        cout << endl;
    }
}

void printTotalBalancesDetails(vector<stClient> clients)
{
    int totalBalances = 0;
    cout << "| Account Number";
    cout << left << setw(40) << " | Client Name";
    cout << left << setw(10) << " | Balance";
    cout << endl
         << "________________________________________________________________________________________" << endl;

    for (stClient &client : clients)
    {
        printTotalBalanceRecord(client);
        totalBalances += client.accountBalance;
        cout << endl;
    }

    cout << "\n\t\tTotal Balances = " << totalBalances << endl;
}

void printAllClients(vector<stClient> clients)
{

    printAllClientsHeader(clients.size());
    printClientsDetails(clients);
}

void printTotalBalancesClients(vector<stClient> clients)
{
    if (clients.size() == 0)
    {
        cout << "No Clients Available in the system" << endl;
        return;
    }
    printTotalBalancesHeader(clients.size());
    printTotalBalancesDetails(clients);
}

bool findClientByAccountNumber(string accountNumber, stClient &client)
{
    vector<stClient> vClients = loadClientDataFromFile(FILENAME);

    for (stClient &c : vClients)
    {
        if (c.accountNumber == accountNumber)
        {
            client = c;
            return true;
        }
    }
    return false;
}

bool findClientByAccountNumberWithoutLoadingFromFile(string accountNumber, vector<stClient> vClients, stClient &client)
{
    for (stClient &c : vClients)
    {
        if (c.accountNumber == accountNumber)
        {
            client = c;
            return true;
        }
    }
    return false;
}

void saveClientsToFile(string FileName, vector<stClient> vClients)
{
    fstream file;
    file.open(FileName, ios::out); // Open in output mode to overwrite the file

    if (file.is_open())
    {
        for (stClient &client : vClients)
        {
            file << convertRecordToLine(client) << endl;
        }
        file.close();
    }
}

void saveClientsMarkedToDeleteToFile(string fileName, vector<stClient> vClients)
{
    fstream file;
    file.open(fileName, ios::out); // Open in output mode to overwrite the file

    if (file.is_open())
    {
        for (stClient &client : vClients)
        {
            if (client.markForDelete == false)
            {
                file << convertRecordToLine(client) << endl;
            }
        }
        file.close();
    }
}

bool markClientForDeleteByAccountNumber(string accountNumber, vector<stClient> &vClients)
{
    for (stClient &c : vClients)
    {
        if (c.accountNumber == accountNumber)
        {
            c.markForDelete = true;
            return true;
        }
    }
    return false;
}

bool deleteClientByAccountNumber(string accountNumber, vector<stClient> &vClients)
{
    stClient client;
    char answer = 'n';

    if (findClientByAccountNumberWithoutLoadingFromFile(accountNumber, vClients, client))
    {
        printClientCard(client);

        cout << "\n\nAre you sure you want to delete this client with this account Number " << client.accountNumber << " y/n ?";
        cin >> answer;

        if (toupper(answer) == 'Y')
        {
            // Mark client for delete
            markClientForDeleteByAccountNumber(accountNumber, vClients);
            saveClientsMarkedToDeleteToFile(FILENAME, vClients);

            // Refresh the vector with the new clients without the clients marked for delete
            vClients = loadClientDataFromFile(FILENAME);
            cout << "\n\nClient Deleted Successfully." << endl;
        }
        else
            cout << "Deleting Was Canceld\n";
        return false;
    }
    else
        cout << "Client with Account Number (" << accountNumber << ") Not Found!" << endl;

    return false;
}

void clearConsole()
{
    // cout << "\033[2J\033[1;1H";
    system("clear");
}

void getBackToTransactionsScreen()
{
    cout << "\nPress any key to get Back to Transactions Menu...";
    cin.ignore();
    cin.get();
    showTransactionScreen();
}

void getBackToMenuScreen()
{
    cout << "\nPress any key to get Back to Main Menu...";
    cin.ignore();
    cin.get();
    printMenuScreen();
}
bool updateClientByAccountNumber(string accountNumber, vector<stClient> &vClients)
{
    stClient client;
    char answer = 'n';

    if (findClientByAccountNumberWithoutLoadingFromFile(accountNumber, vClients, client))
    {
        printClientCard(client);

        cout << "Are you sure you wanna update this client? Y/N" << endl
             << endl;
        cin >> answer;

        if (toupper(answer) == 'Y')
        {
            for (stClient &c : vClients)
            {
                if (c.accountNumber == accountNumber)
                {
                    c = changeClientRecord(accountNumber);
                    break;
                }
            }
            saveClientsToFile(FILENAME, vClients);
            cout << "\n\nClient Updates Successfully." << endl;
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << accountNumber
             << ") is Not Found!" << endl;
    }
    return false;
}
void showDeleteScreen()
{
    if (!CheckPermissions(enUsersMenuPermissions::pDeleteClient))
    {
       AccessDenied();
        return;
    }
    cout << "===============================================================================" << endl;
    cout << "\t\tDelete Client Screen\n";
    cout << "===============================================================================" << endl;
    vector<stClient> vClients = loadClientDataFromFile(FILENAME);
    string accountNumber = MyInputLibrary::readString("Please Account Number? ");
    deleteClientByAccountNumber(accountNumber, vClients);
}

void showUpdateScreen()
{
    if (!CheckPermissions(enUsersMenuPermissions::pUpdateClient))
    {
       AccessDenied();
        return;
    }
    cout << "===============================================================================" << endl;
    cout << "\t\tUpdate Client Screen\n";
    cout << "===============================================================================" << endl;
    vector<stClient> vClients = loadClientDataFromFile(FILENAME);
    string accountNumber = MyInputLibrary::readString("Please Account Number? ");
    updateClientByAccountNumber(accountNumber, vClients);
}

void showClientsScreen()
{
   if (!CheckPermissions(enUsersMenuPermissions::PListClients))
   {
        AccessDenied();
         return;
   }
    
    vector<stClient> vClients = loadClientDataFromFile(FILENAME);
    printAllClients(vClients);
}

void showTotalBalancesScreen()
{
    vector<stClient> vClients = loadClientDataFromFile(FILENAME);
    printTotalBalancesClients(vClients);
}

void ShowAddClientsScreen()
{
    if (!CheckPermissions(enUsersMenuPermissions::pAddNewClients))
    {
       AccessDenied();
        return;
    }
    
    cout << "===============================================================================" << endl;
    cout << "\t\tAdd Client Screen\n";
    cout << "===============================================================================" << endl;
    addClients();
}

void showfindClientScreen()
{
    if (!CheckPermissions(enUsersMenuPermissions::pFindClient))
    {
       AccessDenied();
        return;
    }
    cout << "===============================================================================" << endl;
    cout << "\t\tFind Client Screen\n";
    cout << "===============================================================================" << endl;
    stClient client;
    string accountNumber = MyInputLibrary::readString("Please Enter Account Number? ");
    if (findClientByAccountNumber(accountNumber, client))
    {
        printClientCard(client);
    }
    else
    {
        cout << "\nClient with Account Number (" << accountNumber
             << ") is Not Found!" << endl;
    }
}

void deposiByAccountNumber(double amount, string accountNumber, vector<stClient> &vClients)
{

    char performTransaction;
    cout << "\n\n ARE YOU SURE YOU WANNA PERFORM THIS TRANSACITON? y/n ";
    cin >> performTransaction;
    if (toupper(performTransaction) == 'Y')
    {
        for (stClient &client : vClients)
        {
            if (accountNumber == client.accountNumber)
            {
                client.accountBalance += amount;
                cout << "Done Successfully, new balance " << client.accountBalance << ".\n";
                break;
            }
        }
        saveClientsToFile(FILENAME, vClients);
    }
}

void showDespositScreen()
{
    
    cout << "===============================================================================" << endl;
    cout << "\t\tDeposit Screen\n";
    cout << "===============================================================================" << endl;

    vector<stClient> vClients = loadClientDataFromFile(FILENAME);
    stClient client;
    string accountNumber = MyInputLibrary::readString("Enter The Account Number you wanna Deposit ");
    while (!findClientByAccountNumber(accountNumber, client))
    {
        cout << "Client with [" << accountNumber << "] Does not exsists.\n";

        accountNumber = MyInputLibrary::readString("Enter The Account Number you wanna Deposit");
    }

    printClientCard(client);

    double amount = stod(MyInputLibrary::readString("Enter the deposit amount? "));
    deposiByAccountNumber(amount, accountNumber, vClients);

    getBackToTransactionsScreen();
}

void showWithdrawScreen()
{
    cout << "===============================================================================" << endl;
    cout << "\t\tWithdraw Screen\n";
    cout << "===============================================================================" << endl;

    vector<stClient> vClients = loadClientDataFromFile(FILENAME);
    stClient client;
    string accountNumber = MyInputLibrary::readString("Enter The Account Number you wanna withdraw ");
    // validate that the account number exsist
    while (!findClientByAccountNumber(accountNumber, client))
    {
        cout << "Client with [" << accountNumber << "] Does not exsists.\n";

        accountNumber = MyInputLibrary::readString("Enter The Account Number you wanna withdraw ");
    }

    printClientCard(client);

    double amount = stod(MyInputLibrary::readString("Enter the withdraw amount? "));
    while (amount > client.accountBalance)
    {
        amount = stod(MyInputLibrary::readString("Amount exceeds the balance, you can withdraw up to :  " + to_string(client.accountBalance) + "\nEnter valid amount "));
    }
    deposiByAccountNumber(amount * -1, accountNumber, vClients);
    getBackToTransactionsScreen();
}

void switchingBetweenTransactionScreens(enTransactionsOptions option)
{
    switch (option)
    {
    case enTransactionsOptions::Deposit:
        clearConsole();
        showDespositScreen();
        getBackToTransactionsScreen();
        break;
    case enTransactionsOptions::Withdraw:
        clearConsole();
        showWithdrawScreen();
        getBackToTransactionsScreen();
        break;
    case enTransactionsOptions::TotalBalances:
        clearConsole();
        showTotalBalancesScreen();
        getBackToTransactionsScreen();
        break;
    case enTransactionsOptions::MainMenu:
        clearConsole();
        printMenuScreen();
        break;

    default:
        cout << "Your Enter Wrong Choice enter valid choice from the menu" << endl;
        getBackToTransactionsScreen();
        break;
    }
}
void showTransactionScreen()
{
    if (!CheckPermissions(enUsersMenuPermissions::pTransactions))
    {
       AccessDenied();
        return;
    }
    clearConsole();
    cout << "===============================================================================" << endl;
    cout << "\t\tTransactions Menu Screen\n";
    cout << "===============================================================================" << endl;
    cout << "[1] Deposit." << endl;
    cout << "[2] Withdraw." << endl;
    cout << "[3]Total Balances." << endl;
    cout << "[4] Main Menu." << endl;
    cout << "===============================================================================" << endl;
    enTransactionsOptions option = (enTransactionsOptions)MyInputLibrary::readInRange(1, 4, "Please Enter Number between [1 to 4]?");
    switchingBetweenTransactionScreens(option);
}

// void showExitScreen()
// {
//     cout << "===============================================================================" << endl;
//     cout << "\t\tProgram Ends Hope to See you again):\n";
//     cout << "===============================================================================" << endl;
// }

//-----------------------------------------------------------------------------------------------Course 8 Extension 1----------------------------------------------------------------------------------------------------------

string convertUserRecordToLine(stUser userData, string delm = "#//#")
{

    return userData.username + delm + userData.password + delm + to_string(userData.permissions);
}

stUser ConvertUserLineToRecord(string line, string delm = "#//#")
{
    vector<string> vUser = splitString(line, delm);

    if (vUser.size() < 3)
        throw invalid_argument("Malformed user record");

    stUser user;
    user.username = vUser[0];
    user.password = vUser[1];
    user.permissions = stoi(vUser[2]);

    return user;
}

void printUsersHeader(int usersNumber)
{
    cout << "________________________________________________________________________________________" << endl;
    cout << "\t\tUsers list (" << usersNumber << ") User(s)." << endl;
    cout << "________________________________________________________________________________________" << endl;
}

void printUsersRecord(stUser user)
{
    cout << "| " << left << setw(10) << user.username;
    cout << "| " << left << setw(10) << user.password;
    cout << "| " << left << setw(40) << user.permissions;
}

void printUsersDetails(vector<stUser> users)
{

    cout << left << setw(10) << "| Username";
    cout << left << setw(10) << " | Password";
    cout << left << setw(10) << " | Permissions";
    cout << endl
         << "________________________________________________________________________________________" << endl;

    
    if (users.size() == 1)
    {
        cout << "\t No Available Users in The System Except The Admin!";
        return;
    }
    

    for (stUser &user : users)
    {
        printUsersRecord(user);
        cout << endl;
    }
}

void getBackToUserManagementScreen()
{
    cout << "\nPress any key to get Back to User Management Menu...";
    cin.ignore();
    cin.get();
    showUsersManagementScreen();
}

bool UserExistsByUsername(string username, string fileName)
{
    fstream MyFile;
    MyFile.open(fileName, ios::in); // read Mode
    if (MyFile.is_open())
    {
        string line;
        stUser user;
        while (getline(MyFile, line))
        {
            user = ConvertUserLineToRecord(line);
            if (user.username == username)
            {
                MyFile.close();
                return true;
            }
        }
        MyFile.close();
    }
    return false;
}
int ReadPermissionsToSet()
{
    // char fullPermissions = 'n';
    char answer = 'n';
    int permissions = 0;

    cout << "Do you want to give full access? y/n? ";
    cin >> answer;

    if (toupper(answer) == 'Y')
        return enUsersMenuPermissions::pAll;

    cout << "Do you want to give : \n";
    cout << "Show Client List? y/n? ";
    cin >> answer;

    if (toupper(answer) == 'Y')
    {
        permissions = enUsersMenuPermissions::PListClients;
    }

    cout << "Add New Client? y/n? ";
    cin >> answer;

    if (toupper(answer) == 'Y')
    {
        permissions |= enUsersMenuPermissions::pAddNewClients;
    }

    cout << "Delete Client? y/n? ";
    cin >> answer;

    if (toupper(answer) == 'Y')
    {
        permissions |= enUsersMenuPermissions::pDeleteClient;
    }

    cout << "Update Client? y/n? ";
    cin >> answer;

    if (toupper(answer) == 'Y')
    {
        permissions |= enUsersMenuPermissions::pUpdateClient;
    }

    cout << "Find Client? y/n? ";
    cin >> answer;

    if (toupper(answer) == 'Y')
    {
        permissions |= enUsersMenuPermissions::pFindClient;
    }

    cout << "Transactions? y/n? ";
    cin >> answer;

    if (toupper(answer) == 'Y')
    {
        permissions |= enUsersMenuPermissions::pTransactions;
    }

    cout << "Manage Users? y/n? ";
    cin >> answer;

    if (toupper(answer) == 'Y')
    {
        permissions |= enUsersMenuPermissions::pManageUsers;
    }

    return permissions;
}

stUser ReadNewUser()
{
    stUser user;

    cout << "Enter Username? ";
    // Usage of std::ws will extract all the whitespace character
    getline(cin >> ws, user.username);

    while (UserExistsByUsername(user.username, UsersFileName))
    {
        cout << "User with [" << user.username << "] exists, Enter another Username? ";
        
    }

    cout << "Enter Password? ";
    getline(cin >> ws, user.password);

    user.permissions = ReadPermissionsToSet();

    return user;
}

void AddDataLineToFile(string fileName, string userline)
{
    fstream MyFile;
    MyFile.open(fileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << userline << "\n";
        MyFile.close();
    }
}

void AddNewUser()
{
    stUser user;
    user = ReadNewUser();
    AddDataLineToFile(UsersFileName, convertUserRecordToLine(user));
}

void AddNewUsers()
{
    char wannaAddUsers = 'n';

    do
    {
        cout << "Adding New User:\n\n";

        AddNewUser();
        cout << "User Added successfully, do you want to add more Users? Y/N? ";

        cin >> wannaAddUsers;

    } while (toupper(wannaAddUsers) == 'Y');
}

void MarkUserAsDeleted(string username, vector<stUser> &vUsers)
{
    for (stUser &user : vUsers)
    {
        if (user.username == username)
        {
            user.MarkForDelete = true;
        }
    }
}

void SaveUsersToFileWithoutMarkedDelete(string UsersFileName, vector<stUser> vUsers)
{
    fstream myFile;
    myFile.open(UsersFileName, ios::out);

    if (myFile.is_open())
    {
        for (stUser &user : vUsers)
        {
            if (user.MarkForDelete == false)
            {
                myFile << convertUserRecordToLine(user) << endl;
            }
        }
    }
    myFile.close();
}

bool FindUserByUsername(vector<stUser> vUsers, string username, stUser &foundUser)
{
    for (stUser &user : vUsers)
    {
        if (user.username == username)
        {
            foundUser = user;
            return true;
        }
    }
    return false;
}

void PrintUserCard(stUser user)
{
    int width = 15; // Adjust this number based on your longest label

    cout << endl
         << "The following are User details" << endl << "--------------------------------------------------\n";
    cout << left << setw(width) << "Username    :" << user.username << endl;
    cout << left << setw(width) << "Password    :" << user.password << endl;
    cout << left << setw(width) << "Permission  :" << user.permissions << endl << "--------------------------------------------------\n";
}

void DeleteUser()
{
    char wannaDeleteUser = 'n';
    stUser user;
    string username = "";
    vector<stUser> vUsers = LoadUsersFromFile(UsersFileName);
    cout << "Enter Username You Wanna Delete? ";
    cin >> username;

    if (!FindUserByUsername(vUsers, username, user))
    {
        cout << "User with Username (" << username << ") is Not Found!";
        return;
    }
    if(user.username == "Admin")
    {
        cout << "\nYou cannot Delete This User Because it's Admin.\n";
        getBackToUserManagementScreen();
    }
    
    PrintUserCard(user);
    cout << "Are you sure you wanna delete this User? y/n";
    cin >> wannaDeleteUser;
    if (tolower(wannaDeleteUser) == 'y')
    {
        MarkUserAsDeleted(username, vUsers);
        SaveUsersToFileWithoutMarkedDelete(UsersFileName, vUsers);
        cout << "Delete User successfully\n";
    }
    // else
    //     cout << "Cannot Delete The User\n";
    getBackToUserManagementScreen();
}

void showAddNewUserScreen()
{
    cout << "===============================================================================" << endl;
    cout << "\t\tAdd New User Screen\n";
    cout << "===============================================================================" << endl;
    AddNewUsers();
}

void showListUsersScreen()
{
    vector<stUser> vUsers = LoadUsersFromFile(UsersFileName);
    printUsersHeader(vUsers.size());
    printUsersDetails(vUsers);
}

void showDeleteUserScreen()
{
    cout << "===============================================================================" << endl;
    cout << "\t\tDelete Users Screen\n";
    cout << "===============================================================================" << endl;
    DeleteUser();
}

stUser changeUserRecord(string username)
{
    stUser user;
    user.username = username;
    cout << "Enter Password? ";
    cin >> user.password;
    user.permissions = ReadPermissionsToSet();

    return user;
}
void UpdateUser(string username)
{
    char wannaUpdateUser = 'n';
    stUser user;
    vector<stUser> vUsers = LoadUsersFromFile(UsersFileName);
  
    if (!FindUserByUsername(vUsers, username, user))
    {
        cout << "User with Username(" << username << ") is Not Found!";
        getBackToUserManagementScreen();
    }

    PrintUserCard(user);
    cout << "\nAre you sure you wanna update this User? y/n? ";
    cin >> wannaUpdateUser;

    if (tolower(wannaUpdateUser) == 'y')
    {
       for (stUser &u : vUsers)
       {
            if (u.username == username)
            {
                u = changeUserRecord(username);
            }
       }
       
        SaveUsersToFileWithoutMarkedDelete(UsersFileName, vUsers);
        cout << "User Updated Successfuly!\n";
    }
    else
        cout << "Cannot Update User!\n";
    
    getBackToUserManagementScreen();
    
}
void showUpdateUserScreen()
{
    cout << "===============================================================================" << endl;
    cout << "\t\tUpdate Users Screen\n";
    cout << "===============================================================================" << endl;

    string username = "";
    cout << "Enter Username You Wanna Update? ";
    cin >> username;
    
    UpdateUser(username);
}

void showFindUserScreen()
{
    cout << "===============================================================================" << endl;
    cout << "\t\tFind Users Screen\n";
    cout << "===============================================================================" << endl;
    
    string username = "";
    stUser user;
    vector<stUser> vUsers = LoadUsersFromFile(UsersFileName);
    cout << "Please Enter Username? ";
    cin >> username;

    if (!FindUserByUsername(vUsers, username, user))
    {
        cout << "User with (" << username << ") is Not Found!\n";
        getBackToUserManagementScreen();
    }
    PrintUserCard(user);
    getBackToUserManagementScreen();
}

bool CheckPermissions(enUsersMenuPermissions requiredPermission)
{
    return requiredPermission == enUsersMenuPermissions::pAll ? true : (currentUser.permissions & requiredPermission) == requiredPermission ? true : false;
}

void AccessDenied()
{
    cout << "----------------------------------------\n";
    cout << "Access Denied,\nYou Don't Have Permissions To Do This,\nPlease Contact Your Admin\n";
    cout << "----------------------------------------\n";
    getBackToMenuScreen();
}

void switchingBetweenUsersManagemetnScreens(enUserManagementOptions option)
{
    switch (option)
    {
    case enUserManagementOptions::ListUsers:
        clearConsole();
        showListUsersScreen();
        getBackToUserManagementScreen();
        break;
    case enUserManagementOptions::AddUser:
        clearConsole();
        showAddNewUserScreen();
        getBackToUserManagementScreen();
        break;
    case enUserManagementOptions::DeleteUsers:
        clearConsole();
        showDeleteUserScreen();
        getBackToUserManagementScreen();
        break;
    case enUserManagementOptions::UpdateUsers:
        clearConsole();
        showUpdateUserScreen();
        getBackToUserManagementScreen();
        break;
    case enUserManagementOptions::FindUsers:
        clearConsole();
        showFindUserScreen();
        getBackToUserManagementScreen();
        break;
    case enUserManagementOptions::UserManagementMainMenu:
        clearConsole();
        printMenuScreen();
        break;

    default:
        cout << "Your Enter Wrong Choice enter valid choice from the menu" << endl;
        getBackToUserManagementScreen();
        break;
    }
}

void showUsersManagementScreen()
{
    if (!CheckPermissions(enUsersMenuPermissions::pManageUsers))
    {
       AccessDenied();
       return;
    }

    clearConsole();
    cout << "===============================================================================" << endl;
    cout << "\t\tManage Users Menu Screen\n";
    cout << "===============================================================================" << endl;
    cout << "\t[1] List Users." << endl;
    cout << "\t[2] Add New User." << endl;
    cout << "\t[3] Delete User." << endl;
    cout << "\t[4] Update User." << endl;
    cout << "\t[5] Find User." << endl;
    cout << "\t[6] Main Menu." << endl;
    cout << "===============================================================================" << endl;
    enUserManagementOptions option = (enUserManagementOptions)MyInputLibrary::readInRange(1, 6, "Please Enter Number between [1 to 6]?");
    switchingBetweenUsersManagemetnScreens(option);
}

void switchingBetweenMainMenuScreens(enMainMenuOptions option)
{
    switch (option)
    {
    case enMainMenuOptions::ShowClientList:
        clearConsole();
        showClientsScreen();
        getBackToMenuScreen();

        break;
    case enMainMenuOptions::AddNewClient:
        clearConsole();
        ShowAddClientsScreen();
        getBackToMenuScreen();
        break;
    case enMainMenuOptions::DeleteClient:
        clearConsole();
        showDeleteScreen();
        getBackToMenuScreen();

        break;
    case enMainMenuOptions::UpdateClient:
        clearConsole();
        showUpdateScreen();
        getBackToMenuScreen();

        break;
    case enMainMenuOptions::FindClient:
        clearConsole();
        showfindClientScreen();
        getBackToMenuScreen();
        break;
    case enMainMenuOptions::Transaction:
        clearConsole();
        showTransactionScreen();
        break;
    case enMainMenuOptions::ManageUsers:
        clearConsole();
        showUsersManagementScreen();
        break;
    case enMainMenuOptions::Logout:
        clearConsole();
        LoginScreen();
        // showExitScreen();

        break;
    default:
        cout << "Invalid Option\n";
        break;
    }
}

vector<stUser> LoadUsersFromFile(string fileName)
{
    vector<stUser> vUsers;

    fstream usersStream;
    usersStream.open(fileName, ios::in); // read mode

    if (usersStream.is_open())
    {
        string line;
        stUser user;

        while (getline(usersStream, line))
        {
            user = ConvertUserLineToRecord(line);
            vUsers.push_back(user);
        }

        usersStream.close();
    }
    return vUsers;
}

bool FindUserByUsernameAndPassword(string Username, string Password, stUser &User)
{
    vector<stUser> vUsers = LoadUsersFromFile(UsersFileName);

    for (stUser &u : vUsers)
    {
        if (u.username == Username && u.password == Password)
        {
            User = u;
            return true;
        }
    }

    return false;
}

bool LoadUserInfo(string Username, string Password)
{
    if (FindUserByUsernameAndPassword(Username, Password, currentUser))
        return true;
    else
        return false;
}

void LoginScreen()
{
    bool LoginFaild = false;

    string username, password;

    do
    {
        cout << "===============================================================================" << endl;
        cout << "\t\tLogin\n";
        cout << "===============================================================================" << endl;

        if (LoginFaild)
        {
            cout << "Invalid Username/Password!\n";
        }

        cout << "Enter Username? ";
        cin >> username;

        cout << "Enter Password? ";
        cin >> password;

        LoginFaild = !LoadUserInfo(username, password);

    } while (LoginFaild);

    printMenuScreen();
}

void printMenuScreen()
{
    clearConsole();
    cout << "===============================================================================" << endl;
    cout << "\t\tMain Menu Screen\n";
    cout << "===============================================================================" << endl;
    cout << "\t[1] Show Client List." << endl;
    cout << "\t[2] Add New Client." << endl;
    cout << "\t[3] Delete Client." << endl;
    cout << "\t[4] Update Client." << endl;
    cout << "\t[5] Find Client." << endl;
    cout << "\t[6] Transactions." << endl;
    cout << "\t[7] Manage Users." << endl;
    cout << "\t[8] Logout." << endl;
    cout << "===============================================================================" << endl;
    enMainMenuOptions option = (enMainMenuOptions)MyInputLibrary::readInRange(1, 8, "Please Enter Number between [1 to 8]?");
    switchingBetweenMainMenuScreens(option);
}

int main()
{
    LoginScreen();
}