#include <iostream>
#include<string>
#include<iomanip>
#include<fstream>
#include<vector>

using namespace std;

const string ClientFileName = "Client.txt";

enum eNMenuChoice { show = 1, add = 2, find = 3, update = 4, delt = 5,Trans = 6 , exitt = 7 };
enum eNtranChoice { depo = 1, withd = 2 , totalbal = 3 , mainm = 4};

struct StClient
{
    string Amp;
    string Opcode;
    string Name;
    string Phonon;
    double AccBal;
    bool MarkToDel = false;
    bool MarkToUp = false;
};

string GetClientNoAccount()
{
    string NoAcc;
    cout << "Please Enter Your Account Number :" << endl;
    cin >> NoAcc;
    return NoAcc;
}

vector<string>SplitALLWordInString(string S1, string delim)
{
    vector<string>vStr;
    string Delim = " ";
    string sward;
    short pos = 0;

    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sward = S1.substr(0, pos);
        if (sward != " ")
        {
            vStr.push_back(sward);
        }

        S1.erase(0, pos + delim.length());
    }
    if (S1 != " ")
    {
        vStr.push_back(S1);
    }
    return vStr;
}

StClient ConvertLineToRecord(string line, string delim)
{
    StClient Client;
    vector<string>VsClient = SplitALLWordInString(line, "#//#");

    Client.Amp = VsClient[0];
    Client.Opcode = VsClient[1];
    Client.Name = VsClient[2];
    Client.Phonon = VsClient[3];
    Client.AccBal = stod(VsClient[4]);

    return Client;
}

string ConvertRecordToLine(StClient Client, string Sap = "#//#")
{
    string StClientRecord = " ";

    StClientRecord += Client.Amp + Sap;
    StClientRecord += Client.Opcode + Sap;
    StClientRecord += Client.Name + Sap;
    StClientRecord += Client.Phonon + Sap;
    StClientRecord += Client.AccBal;

    return StClientRecord;

}

vector<StClient>LoadDataFromFileToVector(string filename)
{
    vector<StClient>vClient;
    fstream MyFileName;

    MyFileName.open(filename, ios::in);

    if (MyFileName.is_open())
    {
        string line;
        StClient Client;

        while (getline(MyFileName, line))
        {
            Client = ConvertLineToRecord(line, "#//#");
            vClient.push_back(Client);
        }
        MyFileName.close();
    }
    return vClient;
}

void PrintLineRecord(StClient Client)
{
    cout << " Account Number : " << Client.Amp;
    cout << " Pin Code : " << Client.Opcode;
    cout << " Name : " << Client.Name;
    cout << " Phone : " << Client.Phonon;
    cout << " Account Balance : " << Client.AccBal;
}

bool FindClientAccountByAccNo(StClient Client, string AccNo)
{
    vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);

    for (StClient C : vClient)
    {
        if (C.Amp == AccNo)
        {
            Client = C;
            return true;
        }

    }
    return false;
}

void PrintClientData(StClient Client)
{
    cout << "| " << setw(15) << left << Client.Amp;
    cout << "| " << setw(10) << left << Client.Opcode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phonon;
    cout << "| " << setw(12) << left << Client.AccBal;
}

void PrintAllClientData(vector<StClient>vClient)
{
    cout << "\n\t\t\t\t\tClient List (3) Client (s)." << endl;
    cout << "\n________________________________________________________________________________________________" << endl;


    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone ";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n________________________________________________________________________________________________" << endl;

    for (StClient Client : vClient)
    {
        PrintClientData(Client);
        cout << endl;
    }
    cout << "\n________________________________________________________________________________________________" << endl;
    cout << "__________________________________________________________________________________________________\n" << endl;

}

bool MarkClientForDeleAccountByNo(string AccNo, vector<StClient>vClient, StClient& Client)
{
    for (StClient& C : vClient)
        if (C.Amp == AccNo)
        {
            C.MarkToDel = true;
            return true;
        }
    return false;

}

bool MarkClientForUpAccountByNo(string AccNo, vector<StClient>vClient, StClient& Client)
{
    for (StClient& C : vClient)
        if (C.Amp == AccNo)
        {
            C.MarkToUp = true;
            return true;
        }
    return false;

}

StClient GetBankClientData()
{
    StClient Client;

    cout << "Enter Your Account Number : " << endl;
    getline(cin >> ws, Client.Amp);
    cout << "Enter Pin Code : " << endl;
    getline(cin, Client.Opcode);
    cout << "Enter Your Name : " << endl;
    getline(cin, Client.Name);
    cout << "Enter Your Phone Number : " << endl;
    getline(cin, Client.Phonon);
    cout << "Enter Your Account Balance :" << endl;
    cin >> Client.AccBal;

    return Client;

}

void AddDataLineToFile(string ClientFileName, string Dataline)
{
    fstream MyFileName;

    MyFileName.open(ClientFileName, ios::out | ios::app);
    if (MyFileName.is_open())
    {
        MyFileName << Dataline << endl;
        MyFileName.close();
    }

}

void AddClient()
{
    StClient Client = GetBankClientData();
    AddDataLineToFile(ClientFileName, ConvertRecordToLine(Client));
}

vector<StClient>SaveClientToFileD(string Filename, vector<StClient>vClient)
{
    fstream MyFileName;
    MyFileName.open(Filename, ios::out);
    string DeleteLine;

    if (MyFileName.is_open())
    {

        for (StClient C : vClient)
        {
            if (C.MarkToDel == false)
            {
                DeleteLine = ConvertRecordToLine(C);
                MyFileName << DeleteLine << endl;

            }
        }
        MyFileName.close();


    }
    return vClient;

}

vector<StClient>SaveClientToFileU(string Filename, vector<StClient>vClient)
{
    fstream MyFileName;
    MyFileName.open(Filename, ios::out);
    string DeleteLine;

    if (MyFileName.is_open())
    {

        for (StClient C : vClient)
        {
            if (C.MarkToUp == false)
            {
                DeleteLine = ConvertRecordToLine(C);
                MyFileName << DeleteLine << endl;

            }
        }
        MyFileName.close();


    }
    return vClient;

}

bool DeleteClientAccount(string AccNo, vector<StClient>vClient)
{
    char gx = 'Y';
    StClient Client;

    if (FindClientAccountByAccNo(Client, AccNo))
    {
        PrintLineRecord(Client);
        cout << "Are You Sure You want Delete This Client Account ? " << endl;
        cin >> gx;
        if (gx == 'Y' || gx == 'y')
        {
            MarkClientForDeleAccountByNo(AccNo, vClient, Client);
            SaveClientToFileD(ClientFileName, vClient);
            vClient = LoadDataFromFileToVector(ClientFileName);
            return true;
        }
        else {
            cout << "Client With Account Number ( " << AccNo << " ) Not Found !" << endl;
            return false;
        }

    }
}

StClient ChangeBankClientData(string AccNo)
{
    StClient Client;

    Client.Amp = AccNo;
    cout << "Enter Pin Code : " << endl;
    cin >> Client.Opcode;
    cout << "Enter Your Name : " << endl;
    cin.ignore(1, '\n');
    getline(cin, Client.Name);
    cout << "Enter Your Phone Number : " << endl;
    cin >> Client.Phonon;
    cout << "Enter Your Account Balance :" << endl;
    cin >> Client.AccBal;

    return Client;

}

bool UpdateClientAccount(string AccNo, vector<StClient>vClient)
{
    char gx = 'Y';
    StClient Client;

    if (FindClientAccountByAccNo(Client, AccNo))
    {
        PrintLineRecord(Client);
        cout << "Are You Sure You want Update This Client Account ? " << endl;
        cin >> gx;
        if (gx == 'Y' || gx == 'y')
        {
            for (StClient& C : vClient)
            {
                if (C.Amp == AccNo)
                {
                    C = ChangeBankClientData(AccNo);
                    break;
                }
            }

            SaveClientToFileU(ClientFileName, vClient);

            vClient = LoadDataFromFileToVector(ClientFileName);
        }
        else {
            cout << "Client With Account Number ( " << AccNo << " ) Not Found !" << endl;
            return false;
        }

    }
}

void ShowMenuScreen()
{
    cout << "____________________________________" << endl;
    cout << "                Menu                " << endl;
    cout << "____________________________________" << endl;
    cout << setw(5) << "[1] Show Client Lest " << endl;
    cout << setw(5) << "[2] Add Client " << endl;
    cout << setw(5) << "[3] Find Client  " << endl;
    cout << setw(5) << "[4] Update Client " << endl;
    cout << setw(5) << "[5] Delete Client " << endl;
    cout << setw(5) << "[6] Transactions " << endl;
    cout << setw(5) << "[7] Exit " << endl;

}

void ShowTransMenuScreen()
{
    cout << setw(5) << "[1] Deposit" << endl;
    cout << setw(5) << "[2] WithDraw " << endl;
    cout << setw(5) << "[3] Total Balances  " << endl;
    cout << setw(5) << "[4] Main Menue " << endl;
}

void PrintClientList()
{
    vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);
    PrintAllClientData(vClient);
}

void ShowClientListScreen()
{
    cout << "____________________________________________" << endl;
    cout << "               ShowClientLest               " << endl;
    cout << "____________________________________________" << endl;

}

void AddClients()
{

    char Papain = 'Y';

    do
    {
        system("cls");
        cout << "adding new client ?" << endl;
        AddClient();
        cout << " client adding successfully do you want to add more client ?" << endl;
        cin >> Papain;


    } while (toupper(Papain) == 'Y');


}

void ShowAddClientScreen()
{
    cout << "____________________________________________" << endl;
    cout << "                  Add Client               " << endl;
    cout << "____________________________________________" << endl;

}

void DeleteClient()
{
    string AccNo = GetClientNoAccount();
    vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);
    DeleteClientAccount(AccNo, vClient);
}

void ShowDeleteClientScreen()
{
    cout << "____________________________________________" << endl;
    cout << "               Delete Client                " << endl;
    cout << "____________________________________________" << endl;

}

void UpdateClient()
{
    string AccNo = GetClientNoAccount();
    vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);
    UpdateClientAccount(AccNo, vClient);
}

void ShowUpdateClientScreen()
{
    cout << "____________________________________________" << endl;
    cout << "               Update Client                " << endl;
    cout << "____________________________________________" << endl;

}

void FindClient()
{
    StClient Client;
    string AccNo = GetClientNoAccount();

    if (FindClientAccountByAccNo(Client, AccNo))
    {
        PrintLineRecord(Client);
    }
    else
        cout << "Client With Account Number ( " << AccNo << " ) Not Found !" << endl;
}

void ShowFindClientScreen()
{
    cout << "____________________________________________" << endl;
    cout << "                FindClient                  " << endl;
    cout << "____________________________________________" << endl;

}

eNtranChoice GetTransChoice()
{
    short TranCho = 1;
    cout << "Chose What Do You want To Do (1 to 4)" << endl;
    cin >> TranCho;
    return(eNtranChoice)TranCho;
}

eNMenuChoice GetClientChoice()
{
    short CliCho = 1;
    cout << "Chose What Do You want To Do (1 to 6)" << endl;
    cin >> CliCho;
    return(eNMenuChoice)CliCho;
}

void ShowDepoScreen()
{
    cout << "____________________________________________" << endl;
    cout << "               Deposit Screen               " << endl;
    cout << "____________________________________________" << endl;

}

void DepositFunction()
{
    StClient Client;
    int DeAm = 1;
    vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);
    string Acc = GetClientNoAccount();
    char Per = 'Y';
    cout << " the Following are the client Details : " << endl;
    while (FindClientAccountByAccNo(Client, Acc))
    {
        cout << "________________________________" << endl;
        PrintClientData(Client);
        cout << "________________________________" << endl;
        cout << "Please Enter Deposit Amount : " << endl;
        cin >> DeAm;
        cout << "Are You Sure you Want to Perform This Transaction ? Y/N";
        cin >> Per;

        if (Per == 'Y' || Per == 'y')
        {
            for (StClient C : vClient)
            {
                if (C.Amp == Acc)
                {
                    C.AccBal = C.AccBal + DeAm;
                }
            }
        }

    }
}

void ShowWithDScreen()
{
    cout << "____________________________________________" << endl;
    cout << "               WithDraw Screen              " << endl;
    cout << "____________________________________________" << endl;

}

void ShowExitScreen()
{
    cout << "____________________________________________" << endl;
    cout << "                 Program Ends               " << endl;
    cout << "____________________________________________" << endl;

}

void WithDrawFunction()
{
    StClient Client;
    int WiDr = 1;
    vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);
    string Acc = GetClientNoAccount();
    char Per = 'Y';
    cout << " the Following are the client Details : " << endl;
    while (FindClientAccountByAccNo(Client, Acc))
    {
        cout << "________________________________" << endl;
        PrintClientData(Client);
        cout << "________________________________" << endl;
        cout << "Please Enter WithDraw Amount : " << endl;
        cin >> WiDr;
        cout << "Are You Sure you Want to Perform This Transaction ? Y/N";
        cin >> Per;

        if (Per == 'Y' || Per == 'y')
        {
            for (StClient C : vClient)
            {
                if (C.Amp == Acc)
                {
                    C.AccBal = C.AccBal - WiDr;
                }
            }
        }

    }
}

void ShowTotalBalScreen()
{
    cout << "____________________________________________" << endl;
    cout << "           Total Balances Screen            " << endl;
    cout << "____________________________________________" << endl;

}

double GetTotalBalances()
{
    double TotalB = 1;
    StClient Client;
    vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);

    for (StClient C : vClient)
    {
        TotalB += C.AccBal;
    }
    return TotalB;
}

void ShowTransactionsScreen()
{
    cout << "____________________________________________" << endl;
    cout << "          Transactions Menu Screen          " << endl;
    cout << "____________________________________________" << endl;
}

void TransFunction()
{
    ShowTransactionsScreen();
    ShowTransMenuScreen();
}

void BackToMainMenu()
{
    cout << "Press Any Kay To Go Back To Main Menu " << endl;
    system("pause<0");
    ShowMenuScreen();
    eNMenuChoice choice = GetClientChoice();
}

void CheckTranChoice(eNtranChoice TranChoice)
{
    if (TranChoice == eNtranChoice::depo)
    {
        system("cls");
        ShowDepoScreen();
        DepositFunction();
        TransFunction();
    }

    else if (TranChoice == eNtranChoice::withd)
    {
        system("cls");
        ShowWithDScreen();
        WithDrawFunction();
        TransFunction();
    }

    else if (TranChoice == eNtranChoice::totalbal)
    {
        system("cls");
        ShowTotalBalScreen();
        PrintClientList();
        cout << "                    Total Balances = " << GetTotalBalances() << "                " << endl;
        TransFunction();
    }

    else
    {
        system("cls");
        BackToMainMenu();
    }
}

void CheckClientChoice(eNMenuChoice MenuChoice)
{
    if (MenuChoice == eNMenuChoice::show)
    {
        system("cls");
        ShowClientListScreen();
        PrintClientList();
    }
    else if (MenuChoice == eNMenuChoice::add)
    {
        system("cls");
        ShowAddClientScreen();
        AddClients();
    }
    else if (MenuChoice == eNMenuChoice::find)
    {
        system("cls");
        ShowFindClientScreen();
        FindClient();
    }
    else if (MenuChoice == eNMenuChoice::update)
    {
        system("cls");
        ShowUpdateClientScreen();
        UpdateClient();
    }
    else if (MenuChoice == eNMenuChoice::delt)
    {
        system("cls");
        ShowDeleteClientScreen();
        DeleteClient();
    }
    else if (MenuChoice == eNMenuChoice::Trans)
    {
        system("cls");
        TransFunction();
        CheckTranChoice(GetTransChoice());
    }
    else
    {
        ShowExitScreen();
    }

}

int main()
{

    ShowMenuScreen();
    eNMenuChoice choice = GetClientChoice();
    CheckClientChoice(choice);
    BackToMainMenu();
    CheckClientChoice(choice);


    return 0;
}