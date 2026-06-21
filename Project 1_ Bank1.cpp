#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

const string ClientFileName = "Clients.txt";

void ShowMainMenuScreen();

struct sClients
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;

};

vector<string> SplitString(string S1, string Delim) {

	vector <string> vString;

	short pos = 0;
	string sWord;

	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos);

		if (sWord != "")
		{
			vString.push_back(sWord);
		}

		S1.erase(0, pos + Delim.length());
	}

	if (S1 != "")
	{
		vString.push_back(S1);
	}

	return vString;
}

sClients ConvertLineToRecord(string Line, string Sperator = "#//#") {

	sClients Client;
	vector <string> vClientData;
	vClientData = SplitString(Line, Sperator);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);


	return Client;
}

string ConvertRecordToLine(sClients Client, string Sperator = "#//#") {

	string stClientRecord = "";

	stClientRecord += Client.AccountNumber + Sperator;
	stClientRecord += Client.PinCode + Sperator;
	stClientRecord += Client.Name + Sperator;
	stClientRecord += Client.Phone + Sperator;
	stClientRecord += to_string(Client.AccountBalance);

	return stClientRecord;
}

vector<sClients> LoadClientDataFromFile(string FileName) {

	vector<sClients> vClientsData;
	fstream MyFile;

	MyFile.open(FileName, ios::in);

	sClients Client;
	string Line;

	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			vClientsData.push_back(Client);
		}

		MyFile.close();
	}

	return vClientsData;
}

void PrintShowClient(sClients Client) {

	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;

}

void PrintClientCard(sClients Client) {

	cout << "\nThe Following are the clienrt detalis:";
	cout << "\n------------------------------------------";
	cout << "\nAccount Number : " << Client.AccountNumber;
	cout << "\nPin Code       : " << Client.PinCode;
	cout << "\nName           : " << Client.Name;
	cout << "\nPhone          : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
	cout << "\n------------------------------------------\n";
}

void ShowListScreen() {

	vector<sClients> vClientsData = LoadClientDataFromFile(ClientFileName);

	cout << "\n\t\t\t\t\tClient List (" << vClientsData.size() << ") Client(s).";
	cout << "\n____________________________________________________________";
	cout << "____________________________________________________\n";
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n____________________________________________________________";
	cout << "____________________________________________________\n";

	if (vClientsData.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else

		for (sClients Client : vClientsData)
		{
			PrintShowClient(Client);
			cout << endl;
		}

	cout << "\n____________________________________________________________";
	cout << "____________________________________________________\n";

}

bool ClientExitsByAccountNumber(string FileName, string AccountNumber) {

	vector <sClients> vClientsData;
	fstream MyFile;

	MyFile.open(FileName, ios::in);

	sClients Client;
	string Line;

	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);

			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}

			vClientsData.push_back(Client);
		}
		MyFile.close();
	}

	return false;
}

sClients ReadNewClient() {

	sClients Client;

	cout << "\nEnter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);

	while (ClientExitsByAccountNumber(ClientFileName, Client.AccountNumber))
	{
		cout << "\nClient With [" << Client.AccountNumber << "] already Exits, ";
		cout << "Please Enter Another Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
	}

	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter Account Balance? ";
	cin >> Client.AccountBalance;

	return Client;

}

sClients ChangeUpdateClient(string AccountNumber) {

	sClients Client;

	Client.AccountNumber = AccountNumber;

	cout << "Enter PinCode? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter Account Balance? ";
	cin >> Client.AccountBalance;

	return Client;

}

void AddDataLineToFile(string FileName, string stDataLine) {

	fstream MyFile;

	MyFile.open(FileName, ios::out | ios::app);

	sClients Client;

	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;

	}

}

void AddNewClient() {

	sClients Client;

	Client = ReadNewClient();

	AddDataLineToFile(ClientFileName, ConvertRecordToLine(Client));

}

void AddNewClients() {

	char Answar = 'y';

	do {

		cout << "Adding New Client:\n";

		AddNewClient();

		cout << "\nClient Added Successfully, do you want to add more clients? y/n? ";
		cin >> Answar;

	} while (Answar == 'y' || Answar == 'Y');

}

string ReadClientAccountNumber() {

	string AccountNumber = "";

	cout << "Please Enter Account Number? ";
	cin >> AccountNumber;

	return AccountNumber;
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClients> vClientData, sClients& Clients) {

	for (sClients& C : vClientData)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Clients = C;
			return true;
		}
	}

	return false;
}

bool MarkDeleteClientByAccountNumber(string AccountNumber, vector<sClients>& vClientData) {

	for (sClients& C : vClientData)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

vector<sClients> SaveClientsDataFromFile(string FileName, vector<sClients> vClientData) {

	fstream MyFile;

	MyFile.open(FileName, ios::out);

	string stDataLine;

	if (MyFile.is_open())
	{
		for (sClients C : vClientData)
		{
			if (C.MarkForDelete == false)
			{
				stDataLine = ConvertRecordToLine(C);
				MyFile << stDataLine << endl;
			}
		}
		MyFile.close();
	}

	return vClientData;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClients>& vClientData) {

	sClients Client;

	char Answar = 'y';

	if (FindClientByAccountNumber(AccountNumber, vClientData, Client))
	{
		PrintClientCard(Client);

		cout << "\nAre you sure you want delete this client? y/n? ";
		cin >> Answar;

		if (Answar == 'y' || Answar == 'Y')
		{
			MarkDeleteClientByAccountNumber(AccountNumber, vClientData);

			SaveClientsDataFromFile(ClientFileName, vClientData);

			vClientData = LoadClientDataFromFile(ClientFileName);

			cout << "\nClient Delet Successfully.";
			return true;
		}
	}
	else
	{

		cout << "\nClient With Account Number (" << AccountNumber << ") is Not Found.";
		return false;
	}
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClients>& vClientData) {

	sClients Client;
	char Answar = 'y';


	if (FindClientByAccountNumber(AccountNumber, vClientData, Client))
	{
		PrintClientCard(Client);

		cout << "\nAre you sure you want update this client? y/n? ";
		cin >> Answar;

		if (Answar == 'y' || Answar == 'Y')
		{

			for (sClients& C : vClientData)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeUpdateClient(AccountNumber);
					break;
				}
			}

			SaveClientsDataFromFile(ClientFileName, vClientData);

			cout << "\nClient Update Successfully.";
			return true;
		}

	}
	else
	{
		cout << "\nClient With Account Number (" << AccountNumber << ") is Not Found.";
		return false;
	}
}

void ShowAddClientScreen() {

	cout << "\n--------------------------------\n";
	cout << "\tAdd New Client";
	cout << "\n--------------------------------\n";

	AddNewClients();

}

void ShowDeleteClientScreen() {

	cout << "\n--------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n--------------------------------\n";

	vector<sClients> vClientsData = LoadClientDataFromFile(ClientFileName);
	string AccountNumber = ReadClientAccountNumber();

	DeleteClientByAccountNumber(AccountNumber, vClientsData);
}

void ShowUpdateClientScreen() {

	cout << "\n--------------------------------\n";
	cout << "\tUpdate Client Screen";
	cout << "\n--------------------------------\n";

	vector<sClients> vClientsData = LoadClientDataFromFile(ClientFileName);
	string AccountNumber = ReadClientAccountNumber();

	UpdateClientByAccountNumber(AccountNumber, vClientsData);
}

void ShowFindClientScreen() {


	cout << "\n--------------------------------\n";
	cout << "\tUpdate Client Screen";
	cout << "\n--------------------------------\n";

	vector<sClients> vClientsData = LoadClientDataFromFile(ClientFileName);
	string AccountNumber = ReadClientAccountNumber();
	sClients Client;


	if (FindClientByAccountNumber(AccountNumber, vClientsData, Client))
	{

		PrintClientCard(Client);
	}
	else
	{
		cout << "\nClient With Account Number (" << AccountNumber << ") is Not Found.";
	}

}

void ShowEndScreen() {


	cout << "\n--------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n--------------------------------\n";
}

enum enMainMenu
{
	eList = 1, eAdd = 2, eDelete = 3, eUpdate = 4,
	eFind = 5, eExit = 6
};

void GoToBackMainMenu() {

	cout << "\nPress any key to go back to Main Menu...";
	system("pause>0");
	ShowMainMenuScreen();
}

short ReadMainMenu() {

	short Choice = 0;

	cout << "Chooce What do you want to do? [1 to 6]? ";
	cin >> Choice;

	return Choice;
}

void CheckRead(enMainMenu MainMenu) {

	switch (MainMenu)
	{

	case enMainMenu::eList:
	{

		system("cls");
		ShowListScreen();
		GoToBackMainMenu();
		break;
	}
	case enMainMenu::eAdd:
	{

		system("cls");
		ShowAddClientScreen();
		GoToBackMainMenu();
		break;

	}

	case enMainMenu::eDelete:
	{

		system("cls");
		ShowDeleteClientScreen();
		GoToBackMainMenu();
		break;
	}
	case enMainMenu::eUpdate:
	{

		system("cls");
		ShowUpdateClientScreen();
		GoToBackMainMenu();
		break;
	}

	case enMainMenu::eFind:
	{

		system("cls");
		ShowFindClientScreen();
		GoToBackMainMenu();
		break;
	}

	case enMainMenu::eExit:
	{

		system("cls");
		ShowEndScreen();
		GoToBackMainMenu();
		break;
	}

	}
}

void ShowMainMenuScreen() {

	system("cls");
	cout << "===========================================";
	cout << "\n\tMain Menu Screen\n";
	cout << "===========================================";
	cout << "\n\t[1] Show Client List.";
	cout << "\n\t[2] Show Add New Client.";
	cout << "\n\t[3] Delete Client.";
	cout << "\n\t[4] Update Client Info.";
	cout << "\n\t[5] Find Client.";
	cout << "\n\t[6] Exit.\n";
	cout << "===========================================\n";

	CheckRead((enMainMenu)ReadMainMenu());
}


int main()
{
	ShowMainMenuScreen();
	return 0;
}

