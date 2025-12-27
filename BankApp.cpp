#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>

using namespace std;

const string ClientsFileName = "Clients.txt";

void BankMainMenu();

struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

enum enMainMenuOptions
{
    eListofClients = 1, eAddClient = 2,
    eDeleteClient = 3, eUpdateClient = 4,
    eFindClient = 5, eExit = 6
};

string SpamOneChar(short Num, char Character)
{
    string S1 = "";
    for (short i = 0; i < Num; i++)
    {
        S1 += Character;
    }
    return S1;
}

void SetWidthToText(string Text, short SpaceOfWidth)
{
    cout << " | " << setw(SpaceOfWidth) << left << Text;
}

vector <string> SplitString(string S1, string delim)
{
    short pos = 0;
    string sWord;
    vector <string> vString;

    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != " ")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + delim.length());
    }
    if (S1 != "")
    {
        vString.push_back(S1);
    }
    return vString;
}

sClient ConvertLineToRecord(string Line, string Seperatar = "#//#")
{
    sClient Client;
    vector <string> vClientData;

    vClientData = SplitString(Line, Seperatar);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;
}

string ConvertRecordToLine(sClient Client, string Seperatar = "#//#")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperatar;
    stClientRecord += Client.PinCode + Seperatar;
    stClientRecord += Client.Name + Seperatar;
    stClientRecord += Client.Phone + Seperatar;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;
}

bool CheckIfAccountNumberExist(string AccountNumber, string FileName)
{
    vector <sClient> vClient;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        
        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return false;
            }
            vClient.push_back(Client);
        }
        MyFile.close();
    }
    return true;
}

bool FindAccountByNumber(string AccountNumber, vector <sClient>& vClient, sClient& Client)
{
    for (sClient& C : vClient)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClient)
{
    for (sClient& C : vClient)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

sClient ReadNewClient(vector <sClient> &vClient)
{
    sClient Client;
    cout << "\nEnter account number: " << endl;
    getline(cin >> ws, Client.AccountNumber);
    while (CheckIfAccountNumberExist(Client.AccountNumber, ClientsFileName) == false)
    {
        cout << "\n\nThe account Number(" << Client.AccountNumber << ") already exists! Please enter another account number: " << endl;
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "\nEnter Pincode: " << endl;
    getline(cin, Client.PinCode);
    cout << "\nEnter name: " << endl;
    getline(cin, Client.Name);
    cout << "\nEnter Phone number: " << endl;
    getline(cin, Client.Phone);
    cout << "\nEnter account balance: " << endl;
    cin >> Client.AccountBalance;

    return Client;
}

sClient UpdateClientData(string AccountNumber)
{
    sClient Client;
    Client.AccountNumber = AccountNumber;
    cout << "\nEnter Pincode: " << endl;
    getline(cin >> ws, Client.PinCode);
    cout << "\nEnter name: " << endl;
    getline(cin, Client.Name);
    cout << "\nEnter Phone number: " << endl;
    getline(cin, Client.Phone);
    cout << "\nEnter account balance: " << endl;
    cin >> Client.AccountBalance;

    return Client;
}

string ReadAccountNumber()
{
    string AccountNumber;
    cout << "\nEnter Account number: " << endl;
    getline(cin >> ws, AccountNumber);

    return AccountNumber;
}

short ReadMainMenuOption()
{
    short ChooseNum = 0;
    cout << "Select from the menu above: [1 to 6]: " << endl;
    cin >> ChooseNum;

    return ChooseNum;
}

void SaveAndUpdateDataLineInFile(string Filename, string ClientRecord)
{
    fstream File;
    File.open(Filename, ios::out | ios::app);
    if (File.is_open())
    {
        File << ClientRecord << endl;
        File.close();
    }
}

vector <sClient> SaveDataLineInFile(string Filename, vector <sClient>& vClient)
{
    fstream File;
    string DataLine;
    File.open(Filename, ios::out);
    if (File.is_open())
    {
        for (sClient& Client : vClient)
        {
            if (Client.MarkForDelete == false)
            {
                DataLine = ConvertRecordToLine(Client);
                File << DataLine << endl;
            }
        }
        File.close();
    }

    return vClient;
}

void AddNewClient(vector <sClient>& vClient)
{
    sClient Client;
    Client = ReadNewClient(vClient);
    SaveAndUpdateDataLineInFile(ClientsFileName, ConvertRecordToLine(Client));
}

vector <sClient> LoadClientsRecordFromFile(string FileName)
{
    vector <sClient> vClients;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClients.push_back(Client);
        }

        MyFile.close();
    }

    return vClients;
}

void PrintClientData(sClient Client)
{
    SetWidthToText(Client.AccountNumber, 15);
    SetWidthToText(Client.PinCode, 10);
    SetWidthToText(Client.Name, 50);
    SetWidthToText(Client.Phone, 10);
    SetWidthToText(to_string(Client.AccountBalance), 10);
}

void PrintAClient(sClient AClient)
{
    cout << endl;
    cout << "Client details : " << endl << endl;
    cout << SpamOneChar(40, '-') << endl;
    cout << "Account Number : " << AClient.AccountNumber << endl;
    cout << "Pin Code       : " << AClient.PinCode << endl;
    cout << "Name           : " << AClient.Name << endl;
    cout << "Phone          : " << AClient.Phone << endl;
    cout << "Account Balance: " << to_string(AClient.AccountBalance) << endl;
    cout << SpamOneChar(40, '-') << endl;
    cout << endl;
}

void PrintClients()
{
    vector <sClient> vClients = LoadClientsRecordFromFile(ClientsFileName);

    cout << endl << endl;
    cout << SpamOneChar(50, ' ') << "Clients list (" << vClients.size() << ") Clients" << endl;
    cout << SpamOneChar(120, '_') << endl;
    SetWidthToText("Account Number", 15);
    SetWidthToText("Pin Code", 10);
    SetWidthToText("Client Name", 50);
    SetWidthToText("Phone", 10);
    SetWidthToText("Balance", 10);
    cout << endl;
    cout << SpamOneChar(120, '_') << endl;
    for (sClient& Client : vClients)
    {
        PrintClientData(Client);
        cout << endl;
    }
    cout << SpamOneChar(120, '_') << endl;
}

void PrintCurrentScreenText(string ScreenName)
{
    cout << SpamOneChar(50, '-') << endl << SpamOneChar(15, ' ') << ScreenName << endl << SpamOneChar(50, '-') << endl;
}

void AddClient()
{
    vector <sClient> vClients = LoadClientsRecordFromFile(ClientsFileName);

    char ChoiceChar = 'Y';
    do
    {
        cout << "\nAdd new client: " << endl;
        AddNewClient(vClients);

        cout << "\nNew client has been added. Do you wish to add more clients? (Y/N)" << endl;
        cin >> ChoiceChar;
        if (ChoiceChar == 'y' || ChoiceChar == 'Y')
        {
            system("cls");
        }
    } while (toupper(ChoiceChar) == 'Y');
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClient)
{

    sClient stClient;
    char Answer = 'n';

    if (FindAccountByNumber(AccountNumber, vClient, stClient))
    {
        PrintAClient(stClient);

        cout << "\nAre you sure you want to delete this client data? [Y/N]" << endl;
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClient);
            SaveDataLineInFile(ClientsFileName, vClient);

            vClient = LoadClientsRecordFromFile(ClientsFileName);
            cout << "\nClient number (" << AccountNumber << ") has been deleted successfully." << endl;
            return true;
        }
    }
    else
    {
        cout << "\nClient with account number (" << AccountNumber << ") not found!" << endl;
        return false;
    }
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClient)
{
    sClient stClient;
    char Answer = 'n';

    if (FindAccountByNumber(AccountNumber, vClient, stClient))
    {
        PrintAClient(stClient);

        cout << "\nAre you sure you want to update this client data? [Y/N]" << endl;
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            for (sClient& C : vClient)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = UpdateClientData(AccountNumber);
                    break;
                }
            }
            SaveDataLineInFile(ClientsFileName, vClient);

            cout << "\nClient number (" << AccountNumber << ") has been updated successfully." << endl;
            return true;
        }
    }
    else
    {
        cout << "\nClient with account number (" << AccountNumber << ") not found!" << endl;
        return false;
    }
}

void GoBackToMainMenu()
{
    cout << "\n\nPress any key to return to the main menu..." << endl;
    system("pause>0");
    BankMainMenu();
}

void AddNewClients()
{
    PrintCurrentScreenText("Add New Clients Screen");
    AddClient();
}

void DeleteClientScreen()
{
    PrintCurrentScreenText("Delete Client Screen");
    vector <sClient> vClients = LoadClientsRecordFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

void UpdateClientScreen()
{
    PrintCurrentScreenText("Update Client Data Screen");
    vector <sClient> vClients = LoadClientsRecordFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

void FindClientScreen()
{
    PrintCurrentScreenText("Print Client Screen");
    vector <sClient> vClients = LoadClientsRecordFromFile(ClientsFileName);
    sClient stClient;
    string AccountNumber = ReadAccountNumber();
    
    if (FindAccountByNumber(AccountNumber, vClients, stClient))
    {
        PrintAClient(stClient);
    }
    else
    {
        cout << "\nClient with account number (" << AccountNumber << ") not found!" << endl;
    }
}

void EndScreen()
{
    PrintCurrentScreenText("Program ends");
}

void SelectedItem(enMainMenuOptions MainMenuOption)
{
    system("cls");
    switch (MainMenuOption)
    {
        case enMainMenuOptions::eListofClients:
            {
                //Show all clients
            system("cls");
            PrintClients();

            GoBackToMainMenu();
            break;
            }
            case enMainMenuOptions::eAddClient:
            {
                //add new clients
                system("cls");
                AddNewClients();

                GoBackToMainMenu();
                break;
            }
            case enMainMenuOptions::eDeleteClient:
            {
                //delete client
                system("cls");
                DeleteClientScreen();

                GoBackToMainMenu();
                break;
            }
            case enMainMenuOptions::eUpdateClient:
            {
                //update client data
                system("cls");
                UpdateClientScreen();

                GoBackToMainMenu();
                break;
            }
            case enMainMenuOptions::eFindClient:
            {
                //find client
                system("cls");
                FindClientScreen();

                GoBackToMainMenu();
                break;
            }
            case enMainMenuOptions::eExit:
            {
                system("cls");
                EndScreen();

                break;
            }
    }
}

void BankMainMenu()
{
    system("cls");
    cout << SpamOneChar(50, '=') << endl;
    cout << SpamOneChar(20, ' ') << "Main Menu" << endl;
    cout << SpamOneChar(50, '=') << endl;
    cout << SpamOneChar(10, ' ') << "[1] Show Client List." << endl;
    cout << SpamOneChar(10, ' ') << "[2] Add New Client." << endl;
    cout << SpamOneChar(10, ' ') << "[3] Delete Client." << endl;
    cout << SpamOneChar(10, ' ') << "[4] Update Client Info." << endl;
    cout << SpamOneChar(10, ' ') << "[5] Find Client." << endl;
    cout << SpamOneChar(10, ' ') << "[6] Exit." << endl;
    cout << SpamOneChar(50, '=') << endl;
    SelectedItem((enMainMenuOptions)ReadMainMenuOption());
}

int main()
{
    BankMainMenu();

    system("pause>0");
    return 0;
}