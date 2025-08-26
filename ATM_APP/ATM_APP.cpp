#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;



void ShowManiMenu();
void Login();
void ShowQuickWithdrawScreen();


string ClientsFileName = "h.txt";

enum enMainMenuOptions
{
	eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3, eCheckBalance = 4, eLogout = 5
};

struct stClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};

stClient CurrentClient;

short ReadChoise()
{
	short Choise;
	cout << "Choose what do you want to do [1 to 5] : ";
	cin >> Choise;
	return Choise;
}

short ReadQuickWithdrawAmount()
{
	short WithdrawAmount;
	cout << "Choose what to withdraw from [1] to [8] : ";
	cin >> WithdrawAmount;
	return WithdrawAmount;
}

short ReadDepositAmount()
{
	short DepositAmount;
	do
	{
		cout << "Enter a positive deposit amount : ";
		cin >> DepositAmount;
		
	} while (DepositAmount <0);
	return DepositAmount;
}

short ReadNormalWithdrawAmount()
{
	short WithdrawAmount;
	do
	{
		cout << "Enter an amount multiple of 5's : ";
		cin >> WithdrawAmount;
		
	} while (WithdrawAmount%5);
	return WithdrawAmount;
}

string ConvertRecordToLine(stClient Client, string Separator = "#//#")
{
	string stClientRecord = "";

	stClientRecord += Client.AccountNumber + Separator;
	stClientRecord += Client.PinCode + Separator;
	stClientRecord += Client.Name + Separator;
	stClientRecord += Client.Phone + Separator;
	stClientRecord += to_string(Client.AccountBalance);

	return stClientRecord;
}

vector <stClient> SaveClientDataToFile(string FileName, vector <stClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (stClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

vector<string> SplitString(string Str, string Separator = "#//#")
{
	vector <string> vString;
	short pos = 0;
	string sWord;

	while ((pos = Str.find(Separator)) != std::string::npos)
	{
		sWord = Str.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		Str.erase(0, pos + Separator.length());
	}
	if (Str != "")
	{
		vString.push_back(Str);
	}

	return vString;
}

stClient ConvertLineToRecord(string Line, string Separator = "#//#")
{
	stClient Client;
	vector<string> vClientData;

	vClientData = SplitString(Line, Separator);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);

	return Client;
}

vector <stClient>  LoadClientsDataFromFile(string FileName)
{
	vector <stClient> vClients;
	fstream MyFile;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		stClient Client;

		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

short getQuickWithdrawAmount(short QuickWithdrawOption)
{
	if (QuickWithdrawOption == 1)
		return 20;
	else if (QuickWithdrawOption == 2)
		return  50;
	else if (QuickWithdrawOption == 3)
		return  100;
	else if (QuickWithdrawOption == 4)
		return  200;
	else if (QuickWithdrawOption == 5)
		return  400;
	else if (QuickWithdrawOption == 6)
		return  600;
	else if (QuickWithdrawOption == 7)
		return  800;
	else if (QuickWithdrawOption == 8)
		return  1000;
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector<stClient>& vClients)
{
	//cout << "\nYour balance is " << CurrentClient.AccountBalance << endl;

	char answer = 'y';

	cout << "\n\nAre you sure you want prefrom this trancaction (y/n) : ";
	cin >> answer;


	if (answer == 'y' || answer == 'Y')
	{
		for (stClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientDataToFile(ClientsFileName, vClients);
				cout << "\n\nDone successfully. New balance is : " << C.AccountBalance;
				return true;
			}
		}
		return false;
	}
}

void PerformQuickWithdraw(short QuickWithdrawOption)
{
	if (QuickWithdrawOption == 9)
	{
		return;
	}

	int WithdrawBalance = getQuickWithdrawAmount(QuickWithdrawOption);


	if (WithdrawBalance > CurrentClient.AccountBalance)
	{
		cout << "\nThe amount exceeds your balance, make another choice.\n";   
		cout << "Press Anykey to continue...";  
		system("pause>0");

		ShowQuickWithdrawScreen();
		return;
	}
	vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithdrawBalance * -1, vClients);

	CurrentClient.AccountBalance -= WithdrawBalance;

}

void PerformNormalWithdraw()
{
	int WithdrawBalance = ReadNormalWithdrawAmount();

	if (WithdrawBalance > CurrentClient.AccountBalance)
	{
		cout << "\nThe amount exceeds your balance, make another choice.\n";
		cout << "Press Anykey to continue...";
		system("pause>0");

		ShowManiMenu();
		return;
	}

	vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithdrawBalance * -1, vClients);

	CurrentClient.AccountBalance -= WithdrawBalance;
}

void PerformDepositAmount()
{
	int DepositBalance = ReadDepositAmount();

	vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, DepositBalance , vClients);
	CurrentClient.AccountBalance += DepositBalance;
}

void ShowQuickWithdrawScreen()
{
	system("cls");
	cout << "============================================\n";
	cout << "\tQuick Withdraw\n";
	cout << "============================================\n";
	cout << "\t[1] 20\t\t[2] 50\n\t[3] 100\t\t[4] 200\n\t[5] 400\t\t[6] 600\n\t[7] 800\t\t[8] 1000\t\n\t[9] Eixt\n";
	cout << "============================================\n";

	PerformQuickWithdraw(ReadQuickWithdrawAmount());

}

void ShowNormalWithdrawScreen()
{
	system("cls");
	cout << "____________________________________________\n";
	cout << "\tNormal Withdraw Screen" << endl;
	cout << "____________________________________________\n";

	PerformNormalWithdraw();
}

void ShowDepositScreen()
{
	system("cls");
	cout << "____________________________________________\n";
	cout << "\tDeposit Screen" << endl;
	cout << "____________________________________________\n";

	PerformDepositAmount();

}

void ShowCheckBalanceScreen()
{
	system("cls");
	cout << "____________________________________________\n";
	cout << "\tCheck Balance Screen" << endl;
	cout << "____________________________________________\n";

	cout << "\nYour balance is " << CurrentClient.AccountBalance;
}

bool FindClientByAccountNumberAndPinCode(string AccountNumber , string PinCode ,stClient &Client )
{
	vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	for (stClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber && C.PinCode == PinCode)
		{
			CurrentClient = C;
			return true;
		}
	}
	return false;
}

void GoBackToMainMenu()
{
	cout << "\n\nPress any key to go back to main menu ....";
	system("pause>0");
	ShowManiMenu();
}

void GoBackToLogin()
{
	Login();
}

enMainMenuOptions PerFromMainMenuOptions(enMainMenuOptions MainMenuOptoins)
{
	
	switch (MainMenuOptoins)
	{

	case enMainMenuOptions::eQuickWithdraw:
		ShowQuickWithdrawScreen();
		GoBackToMainMenu();
		break;

	case enMainMenuOptions::eNormalWithdraw:
		ShowNormalWithdrawScreen();
		GoBackToMainMenu();
		break;

	case enMainMenuOptions::eDeposit:
		ShowDepositScreen();
		GoBackToMainMenu();
		break;

	case enMainMenuOptions::eCheckBalance:
		ShowCheckBalanceScreen();
		GoBackToMainMenu();
		break;

	case enMainMenuOptions::eLogout:
		GoBackToLogin();
		break;
	}
	return MainMenuOptoins;
}

void ShowManiMenu()
{
	system("cls");
	cout << "============================================\n";
	cout << "\tATM Main Menu Screen\n";
	cout << "============================================\n";
	cout << "[1] Quick Withdraw.\n";
	cout << "[2] Normal Withdraw.\n";
	cout << "[3] Deposit.\n";
	cout << "[4] Check Balance.\n";
	cout << "[5] Logout.\n";
	cout << "============================================\n";

	PerFromMainMenuOptions((enMainMenuOptions)ReadChoise());
}

bool CheckClientInformaitions(string AccountNumber, string PinCode)
{
	if (FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, CurrentClient))
		return true;
	else
		return false;
}

void Login()
{
	string AccountNumber;
	string PinCode;
	bool LoginFailed = false;

	do
	{
		system("cls");
		cout << "_____________________________________________\n";
		cout << "\t\tLogin Screen";
		cout << "\n_____________________________________________\n";

		if (LoginFailed)
			cout << "Invalid AccountNumber\n\n";

		cout << "Enter Account Number : ";
		cin >> AccountNumber;

		cout << "Enter Pin Code : ";
		cin >> PinCode;

		LoginFailed = !CheckClientInformaitions(AccountNumber,PinCode);
	} while (LoginFailed);

	ShowManiMenu();
}




int main()
{
	Login();
}
