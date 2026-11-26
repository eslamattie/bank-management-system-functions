#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;
void performLoginScreen();
void ShowLoginScreen();
const string ClaentsFileName = "Clients.txt";
const string UserssFileName = "Users.txt";
struct sClient
{
	string name;
	string AccountNumber;
	string pincode;
	string phone;
	double accountpalance;
	bool MarkforDelet = false;
	bool MarkforUpdet = false;
};
struct sUsers
{
	string UserName;
	int passowrd;
	short permiscons;
	bool MarkforDelet = false;
	bool MarkforUpdet = false;
	
};
sUsers CurrentUser;
string readUsername()
{
	string Username;
	cout << "Enter Username?";
	cin >> Username;
	return Username;
}
int readPassowrd()
{
	int Passowrd;
	cout << "Enter Passowrd?";
	cin >> Passowrd;
	return Passowrd;
}
string ReadString(string s1)
{
	string S1;
	cout << s1;
	getline(cin >> ws, S1);
	return S1;
}
vector<string>SplitString(string s, string delim = "#//#")
{
	vector<string>AllToken;
	short Pos = 0;
	string token = "";
	while ((Pos = s.find(delim)) != string::npos)
	{
		token = s.substr(0, Pos);
		AllToken.push_back(token);
		s.erase(0, Pos + delim.length());
	}
	if (s != delim)
	{
		AllToken.push_back(s);
	}
	return AllToken;
}

sClient ConvertLinetoRecord(string s1, string delim = "#//#")
{
	sClient clien;
	vector<string>eachword = SplitString(s1, delim);
	clien.AccountNumber = eachword[0];
	clien.pincode = eachword[1];
	clien.name = eachword[2];
	clien.phone = eachword[3];
	clien.accountpalance = stod(eachword[4]);
	return clien;
}

string ConvertRecordToLine(sClient claen1, string delim = "#//#")
{

	string line = "";
	line += claen1.AccountNumber + delim;
	line += claen1.pincode + delim;
	line += claen1.name + delim;
	line += claen1.phone + delim;
	line += to_string(claen1.accountpalance);
	return line;
}
string ConvertRecordToLineUser(sUsers user, string delim = "#//#")
{

	string line = "";
	line += user.UserName + delim;
	line += to_string(user.passowrd) + delim;
	line += to_string(user.permiscons);
	return line;
}
bool FindClientByAccountNumber(string AccountNumber, vector <sClient>& vClients, sClient& Client)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;

}
vector<sClient>LoadclienDateFromfile()
{

	fstream File;
	string Line;
	vector<sClient>Vclient;
	sClient client;
	File.open(ClaentsFileName, ios::in);

	if (File.is_open())
	{
		while (getline(File, Line))
		{
			client = ConvertLinetoRecord(Line);
			Vclient.push_back(client);
		}

		File.close();
	}
	return Vclient;
}
sClient readclaeninfo()
{
	vector <sClient> vClients = LoadclienDateFromfile();
	sClient claen1;
	cout << "Enter Account Number? ";
	getline(cin >> ws, claen1.AccountNumber);
	while (FindClientByAccountNumber(claen1.AccountNumber, vClients, claen1))
	{

		cout << "Client With [" << claen1.AccountNumber << "] alreday exists, Enter another Account Number ? ";
		getline(cin >> ws, claen1.AccountNumber);

	};
	cout << "Enter Pin Code? ";
	getline(cin, claen1.pincode);
	cout << "Enter Name? ";
	getline(cin, claen1.name);
	cout << "Enter Account Phone? ";
	getline(cin, claen1.phone);
	cout << "Enter Account Balance? ";
	cin >> claen1.accountpalance;
	return claen1;
}
void AddClentoFile(string s1)
{
	fstream File;
	File.open(ClaentsFileName, ios::out | ios::app);

	if (File.is_open())
	{
		File << s1 << endl;
	}
	File.close();
}
void AddUserFile(string s1)
{
	fstream File;
	File.open(UserssFileName, ios::out | ios::app);

	if (File.is_open())
	{
		File << s1 << endl;
	}
	File.close();
}
void AddNewClaent()
{
	AddClentoFile(ConvertRecordToLine(readclaeninfo()));
}

void AddClientAsYouWantAsYouNead()
{
	char AddMore = 'y';
	do
	{
		cout << "------------------------------------------\n";
		cout << "\tAdd New Clients Screen\n";
		cout << "------------------------------------------\n";
		cout << "Adding New Client:\n\n";
		AddNewClaent();
		cout << "\nClient Added Successfully,Do You Want To Add More Claent Y/N : ";
		cin >> AddMore;
		if (toupper(AddMore) == 'Y')
			system("cls");
	} while (toupper(AddMore) == 'Y');
}

void PrintClientRecord(sClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "---------------------------------------";
	cout << "\nAccout Number  : " << Client.AccountNumber;
	cout << "\nPin Code       : " << Client.pincode;
	cout << "\nName           : " << Client.name;
	cout << "\nPhone          : " << Client.phone;
	cout << "\nAccount Balance: " << Client.accountpalance;
	cout << "\n---------------------------------------\n";
}
void printclaentrecord(sClient claen)
{
	cout << "| " << setw(15) << left << claen.AccountNumber;
	cout << "| " << setw(10) << left << claen.pincode;
	cout << "| " << setw(40) << left << claen.name;
	cout << "| " << setw(12) << left << claen.phone;
	cout << "| " << setw(12) << left << claen.accountpalance;

}

void printAllClaentList()
{
	vector<sClient>ClaenInfo = LoadclienDateFromfile();
	cout << "\n\t\t\t\t\tClient List (" << ClaenInfo.size() << ") Client(s).";
	cout << "\n\n----------------------------------------------------------------------------------------------------------\n\n";
	cout << "| " << left << setw(15) << "Accout Number" << "| " << left << setw(10) << "Pin Code" << "| " << left << setw(40) << "Client Name" << "| " << left << setw(12) << "Phone" << "| " << left << setw(12) << "Balance";
	cout << "\n\n-----------------------------------------------------------------------------------------------------------\n\n";
	for (sClient claen : ClaenInfo)
	{
		printclaentrecord(claen);
		cout << endl;
	}
	cout << "----------------------------------------------------------------------------------------------------------\n\n";

}

bool MarkclientforDeletByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	for (sClient& client : vClients)
	{
		if (client.AccountNumber == AccountNumber)
		{
			client.MarkforDelet = true;
			return true;
		}
	}
	return false;
}
void SaveClientsDateToFileWithoutTheDelet(vector <sClient> vClients)
{
	fstream File;
	File.open(ClaentsFileName, ios::out);
	string DateLine;

	if (File.is_open())
	{
		for (sClient& c : vClients)
		{
			if (c.MarkforDelet == false)
			{
				DateLine = ConvertRecordToLine(c);
				File << DateLine << endl;
			}
		}

		File.close();
	}
}
void findandprintclaient(vector <sClient>& vClients)
{
	cout << "------------------------------------------\n";
	cout << "Find Clients Screen\n";
	cout << "------------------------------------------\n";
	string AccountNumber = ReadString("Please Enter AccountNumber? ");
	sClient Client;
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);
	}
	else
	{
		cout << "\nClient With Account Number  (" << AccountNumber << ") Is Not Found!\n" << endl;
		return;
	}
}
void DeleteClientDateFromFile(vector <sClient>& vClients)
{
	cout << "------------------------------------------\n";
	cout << "\tDelete Clients Screen\n";
	cout << "------------------------------------------\n";
	string AccountNumber = ReadString("Please Enter AccountNumber? ");
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);

		cout << "\nAre You Sure You Want To Delete this Client? y/n ? ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			MarkclientforDeletByAccountNumber(AccountNumber, vClients);
			SaveClientsDateToFileWithoutTheDelet(vClients);
			cout << "\nClien Delet Successfully.\n\n";
			vClients = LoadclienDateFromfile();
		}
	}
	else
	{
		cout << "\nClient With Account Number  (" << AccountNumber << ") Is Not Found!\n" << endl;
		return;
	}
}

void MarkForUpdetClient(string AccountNumber, sClient& client, vector<sClient>& Vclient)
{
	for (sClient& client : Vclient)
	{
		if (client.AccountNumber == AccountNumber)
		{
			client.MarkforUpdet = true;
			return;
		}
	}

}
void SaveClientToFileAfterUpdet(vector<sClient>& Vclient)
{
	fstream File;
	string Line;
	File.open(ClaentsFileName, ios::out);

	if (File.is_open())
	{
		for (sClient& c : Vclient)
		{
			if (c.MarkforUpdet == false)
			{
				Line = ConvertRecordToLine(c);
				File << Line << endl;
			}
		}
		File.close();
	}
}
sClient changeClient(string AccountNumber)
{
	sClient c;
	c.AccountNumber = AccountNumber;
	cout << "Enter Pin Code? ";
	getline(cin >> ws, c.pincode);
	cout << "Enter Name? ";
	getline(cin, c.name);
	cout << "Enter Account Phone? ";
	getline(cin, c.phone);
	cout << "Enter Account Balance? ";
	cin >> c.accountpalance;
	return c;
}
void UpdateClient(vector <sClient>& vClients)
{

	cout << "------------------------------------------\n";
	cout << "\tUpdete Clients Screen\n";
	cout << "------------------------------------------\n";
	string AccountNumber = ReadString("Please Enter AccountNumber? ");
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientRecord(Client);

		cout << "\nAre You Sure You Want To Updet this Client? y/n ? ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			for (sClient& c : vClients)
			{
				if (c.AccountNumber == AccountNumber)
				{
					c = changeClient(AccountNumber);
					break;
				}

			}
			SaveClientToFileAfterUpdet(vClients);
			cout << "\nClien Update Successfully.";
		}
	}
	else
	{
		cout << "\nClient With Account Number  (" << AccountNumber << ") Is Not Found!" << endl;
		return;
	}
}
void showexitscreen()
{

	cout << "------------------------------------------\n";
	cout << "\tProgram Ends :-)\n";
	cout << "------------------------------------------\n";
	system("pause>0");
}
enum enbanklist { ShowClient = 1, AddNew = 2, Delete = 3, Update = 4, Find = 5, TransacthionMenu = 6, ManageUsers = 7, Logout = 8 };
enum enTransactionslist { Deposit = 1, withdraw = 2, TotalBalances = 3, MainMenue = 4 };
enum enBankUser { eShowlistUsers = 1, eAddNewUser = 2, eDeleteUser = 3, eUpdetUser = 4, eFindUser = 5, eMainMenu = 6 };
enum enpermesions { pShowClient = 1, pAddNew = 2, pDelete = 4, pUpdate = 8, pFind = 16, pTransacthionMenu = 32, pManageUsers = 64 };
bool Haspermissons(enpermesions enpermisons,int CurrentUserpermiscons)
{
	if (CurrentUserpermiscons ==-1)
	{
		return true;
	}
	return((enpermisons & CurrentUserpermiscons) == enpermisons);
}
void performtransacthion(enTransactionslist num);
void performManageUsers(enBankUser User);
int readMeinMenuOpthion()
{
	int num = 0;
	cin >> num;
	return num;
}
int readManageMeneuOpthion()
{
	int num = 0;
	cin >> num;
	return num;
}
void performMeinMenuOpthion(enbanklist num);

void printManagerecord(sUsers User)
{

	cout << "| " << setw(15) << left << User.UserName;
	cout << "| " << setw(10) << left << User.passowrd;
	cout << "| " << setw(10) << left << User.permiscons;
	cout << endl;

}
void printManageuserrecord(sUsers& User)
{

	cout << "The Following are the client deteils:\n";
	cout << "--------------------------------------\n";
	cout << "User Name        :" << User.UserName << endl;
	cout << "User passowrd    :" << User.passowrd << endl;
	cout << "User permissions :" << User.permiscons << endl;
	cout << "--------------------------------------\n\n";
	cout << endl;

}
sUsers ConvertLineofUserToRecord(string s1)
{
	sUsers user;
	vector<string>Vstring;
	Vstring = SplitString(s1);
	user.UserName = Vstring[0];
	user.passowrd = stoi(Vstring[1]);
	user.permiscons = stoi(Vstring[2]);
	return user;
}
vector<sUsers>LoadUsersDatefromfile()
{
	string s1;
	vector<sUsers>vUsers;
	fstream File;
	File.open(UserssFileName, ios::in);
	if (File.is_open())
	{
		while (getline(File, s1))
		{
			vUsers.push_back(ConvertLineofUserToRecord(s1));
		}
		File.close();
	}
	return vUsers;
}
void printAllManagerList()
{
	system("cls");
	vector<sUsers>vUsers = LoadUsersDatefromfile();
	cout << "\n\t\t\t\t\tClient List (" << vUsers.size() << ") Manager(s).";
	cout << "\n\n----------------------------------------------------------------------------------------------------------\n\n";
	cout << "| " << left << setw(15) << "User Name" << "| " << left << setw(10) << "passowrd" << "| " << left << setw(10) << "permiscons";
	cout << "\n\n-----------------------------------------------------------------------------------------------------------\n\n";
	for (sUsers& User : vUsers)
	{
		printManagerecord(User);
		cout << endl;
	}
	cout << "----------------------------------------------------------------------------------------------------------\n\n";

}

void ShowMainMenueScreen()
{
	system("cls");
	cout << "================================================\n";
	cout << "\t\tMainManyScreen\n";
	cout << "================================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Manage User.\n";
	cout << "\t[8] Logout.\n";
	cout << "================================================\n";
	cout << "Choose Waht do you Want to do? [1 to 8]? ";
	performMeinMenuOpthion(enbanklist(readMeinMenuOpthion()));
}
void ShowManageUsersScreen()
{

	system("cls");
	cout << "================================================\n";
	cout << "\t\tManage Users Menue Screen\n";
	cout << "================================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New Users.\n";
	cout << "\t[3] Delete User.\n";
	cout << "\t[4] Update User.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] MainMany.\n";
	cout << "================================================\n";
	cout << "Choose Waht do you Want to do? [1 to 6]? ";
	performManageUsers(enBankUser(readManageMeneuOpthion()));
}
void GoBackToManageMenu()
{

	cout << "press any key to go back to Main Menue...";
	system("pause>0");
	system("cls");
	ShowManageUsersScreen();
}

int readtransacthion()
{
	int num;
	cin >> num;
	return num;
}

enum enTransactionType { etdeposit = 1, eTWithdraw = -1 };
void DepositerorWithDrow(enTransactionType Transaction = enTransactionType::etdeposit)
{
	double transactionAmount;
	vector<sClient> vClients = LoadclienDateFromfile();
	string AccountNumber = ReadString("Please Enter AccountNumber? ");
	sClient foundClient;
	while (!FindClientByAccountNumber(AccountNumber, vClients, foundClient))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadString("Please Enter AccountNumber? ");
	}

	PrintClientRecord(foundClient);
	if (Transaction == enTransactionType::etdeposit)
	{
		cout << "\nPlease enter Deposit amount? ";
		cin >> transactionAmount;

	}
	else
	{

		cout << "\nPlease enter WithDrow amount? ";
		cin >> transactionAmount;
		while (transactionAmount > foundClient.accountpalance)
		{
			cout << "Amount Exceeds the balance, you can WithDrow up to :" << foundClient.accountpalance << endl;
			cout << "Please enter another amount? ";
			cin >> transactionAmount;
		}
		transactionAmount = (transactionAmount * -1);
	}
	cout << "\nAre you sure you want to perform this transaction? y/n ? ";

	char Answer;
	cin >> Answer;

	if (toupper(Answer) == 'Y')
	{
		for (sClient& currentClient : vClients)
		{
			if (currentClient.AccountNumber == AccountNumber)
			{
				currentClient.accountpalance += transactionAmount;
				SaveClientToFileAfterUpdet(vClients);
				cout << "\n\n\nDone Successfuly.New Balance is:" << currentClient.accountpalance;
				return;
			}

		}


	}
}
void ShowDebositScreen()
{

	cout << "\n-------------------------------------\n";
	cout << "\tDeposit Screen\n";
	cout << "-------------------------------------\n\n";
	DepositerorWithDrow();
}
void ShowWithdrawScreen()
{

	cout << "\n-------------------------------------\n";
	cout << "\tWithdraw Screen\n";
	cout << "-------------------------------------\n\n";
	DepositerorWithDrow(enTransactionType::eTWithdraw);
}
void GoBackToMainMenu()
{

	cout << "press any key to go back to Main Menue...";
	system("pause>0");
	system("cls");
	ShowMainMenueScreen();
}
void NoPermisshonsscreen()
{
	cout << "\n------------------------------------\n";
	cout << "Access Denied,\n";
	cout << "You don't have permissions To Do This,\n";
	cout << "Please Conact Your Admin.";
	cout << "\n------------------------------------\n\n\n";
	GoBackToMainMenu();
}
/*void ShowTransactionsMenueScreen()
{
	enTransactionslist choice;

	do
	{
		system("cls");

		cout << "================================================\n";
		cout << "\t\tTransactions Menue Screen\n";
		cout << "================================================\n";
		cout << "\t[1] Deposit.\n";
		cout << "\t[2] Withdraw.\n";
		cout << "\t[3] Total Balances.\n";
		cout << "\t[4] Main Menue.\n";
		cout << "================================================\n";
		cout << "Choose What do you Want to do? [1 to 4]? ";

		choice = enTransactionslist(readtransacthion());

		if (choice != enTransactionslist::MainMenue)
		{
			performtransacthion(choice);
		}

	} while (choice != enTransactionslist::MainMenue);

	system("cls");
}*/
void ShowTransactionsMenueScreen()
{

	system("cls");

	cout << "================================================\n";
	cout << "\t\tTransactions Menue Screen\n";
	cout << "================================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "================================================\n";
	cout << "Choose What do you Want to do? [1 to 4]? ";
	performtransacthion(enTransactionslist(readtransacthion()));
}
int givePermissions()
{
	int Permissions = 0;
	char Answer = 'n';
	cout << "\nDo You Want to give full access?y/n? ";
	cin >> Answer;
	cout << "\n";
	if (toupper(Answer) == 'Y')
	{
		return -1;
	}
	cout << "\nDo You Want to give access to :\n";
	cout << "\nShow Client List?y/n? ";
	cin >> Answer;
	cout << "\n";	
	if (toupper(Answer) == 'Y')
	{
		Permissions |= enpermesions::pShowClient;
	}
	cout << "\nAdd New Client?y/n? ";
	cin >> Answer;
	cout << "\n";
	if (toupper(Answer) == 'Y')
	{
		Permissions |= enpermesions::pAddNew;
	}
	cout << "\nDelete Client?y/n? ";
	cin >> Answer;
	cout << "\n";
	if (toupper(Answer) == 'Y')
	{
		Permissions |= enpermesions::pDelete;
	}
	cout << "\nUpdate Client?y/n? ";
	cin >> Answer;
	cout << "\n";
	if (toupper(Answer) == 'Y')
	{
		Permissions |= enpermesions::pUpdate;
	}
	cout << "\nFind Client?y/n? ";
	cin >> Answer;
	cout << "\n";
	if (toupper(Answer) == 'Y')
	{
		Permissions |= enpermesions::pFind;
	}
	cout << "\nTransactions?y/n? ";
	cin >> Answer;
	cout << "\n";
	if (toupper(Answer) == 'Y')
	{
		Permissions |= enpermesions::pTransacthionMenu;
	}
	cout << "\nManage User?y/n? ";
	cin >> Answer;
	cout << "\n";
	if (toupper(Answer) == 'Y')
	{
		Permissions |= enpermesions::pManageUsers;
	}
	return Permissions;
}

void performMeinMenuOpthion(enbanklist chooise)
{
	system("cls");
	vector<sClient> ClaenInfo = LoadclienDateFromfile();
	switch (chooise)
	{
	case enbanklist::ShowClient:
		Haspermissons(enpermesions::pShowClient, CurrentUser.permiscons) ? printAllClaentList() : NoPermisshonsscreen();
		GoBackToMainMenu();
		break;
	case enbanklist::AddNew:
		Haspermissons(enpermesions::pAddNew, CurrentUser.permiscons) ? AddClientAsYouWantAsYouNead() : NoPermisshonsscreen();
		GoBackToMainMenu();
		break;
	case enbanklist::Delete:
		Haspermissons(enpermesions::pDelete, CurrentUser.permiscons) ? DeleteClientDateFromFile(ClaenInfo) : NoPermisshonsscreen();
		GoBackToMainMenu();
		break;
	case enbanklist::Update:
		Haspermissons(enpermesions::pUpdate, CurrentUser.permiscons) ? UpdateClient(ClaenInfo) : NoPermisshonsscreen();
		GoBackToMainMenu();
		break;
	case enbanklist::Find:
		Haspermissons(enpermesions::pFind, CurrentUser.permiscons) ? findandprintclaient(ClaenInfo) : NoPermisshonsscreen();
		GoBackToMainMenu();
		break;
	case enbanklist::TransacthionMenu:
		Haspermissons(enpermesions::pTransacthionMenu, CurrentUser.permiscons) ? ShowTransactionsMenueScreen() : NoPermisshonsscreen();
		break;
	case enbanklist::ManageUsers:
		Haspermissons(enpermesions::pManageUsers, CurrentUser.permiscons) ? ShowManageUsersScreen() : NoPermisshonsscreen();
		break;
	case enbanklist::Logout:
		ShowLoginScreen();
		return;
	}


}

void printclaentBalance(sClient claen)
{

	cout << "| " << setw(15) << left << claen.AccountNumber;
	cout << "| " << setw(40) << left << claen.name;
	cout << "| " << setw(12) << left << claen.accountpalance;
}
void TotalBalance()
{
	vector<sClient> ClaenInfo = LoadclienDateFromfile();
	double TotalBalance = 0;
	cout << "\n\t\t\t\t\tBalances List (" << ClaenInfo.size() << ") Client(s).\n";

	cout << "\n\n----------------------------------------------------------------------------------------------\n\n";
	cout << "| " << left << setw(15) << "Accout Number" << "| " << left << setw(40) << "Client Name" << "| " << left << setw(12) << "Balance";
	cout << "\n\n----------------------------------------------------------------------------------------------\n\n";
	for (sClient& claen : ClaenInfo)
	{
		printclaentBalance(claen);
		TotalBalance += claen.accountpalance;
		cout << endl;
	}
	cout << "----------------------------------------------------------------------------------------------\n\n";
	cout << "\t\t\t\t\tTotal Balance = " << TotalBalance << endl;
}

void GoBackToTransacthionMenu()
{
	cout << "\n\npress any key to go back to Transactions Menue...";
	system("pause>0");
	ShowTransactionsMenueScreen();
}
void performtransacthion(enTransactionslist num)
{
	system("cls");
	switch (num)
	{
	case enTransactionslist::Deposit:
		ShowDebositScreen();
		GoBackToTransacthionMenu();
		break;
	case enTransactionslist::withdraw:
		ShowWithdrawScreen();
		GoBackToTransacthionMenu();
		break;
	case enTransactionslist::TotalBalances:
		TotalBalance();
		GoBackToTransacthionMenu();
		break;
	case enTransactionslist::MainMenue:
		ShowMainMenueScreen();
		break;

	}
}

bool FindUserbyUsernameandpassowrd(sUsers& User)
{

	vector<sUsers>vUsers;
	vUsers = LoadUsersDatefromfile();	
	string username = readUsername();
	int passowrd = readPassowrd();
	for (sUsers& v : vUsers)
	{
		if ((v.UserName == username) && (v.passowrd == passowrd))
		{
			User = v;
			return true;
		}

	}
	return false;
}
bool FindUserbyUsername(string username, vector<sUsers>& vUsers, sUsers& User)
{

	vUsers = LoadUsersDatefromfile();
	cout << endl;
	for (sUsers& v : vUsers)
	{
		if ((v.UserName == username))
		{
			User = v;
			return true;
		}
	}
	return false;
}

void AddNewUser()
{
	vector<sUsers>vuser = LoadUsersDatefromfile();
	sUsers user;
	string username = readUsername();
	while (FindUserbyUsername(username, vuser, user))
	{
		cout << "User With [" << username << " ] already exists, Enter another UserName? ";
		cin >> username;
	}
	user.UserName = username;
	user.passowrd = readPassowrd();
	user.permiscons = givePermissions();
	AddUserFile(ConvertRecordToLineUser(user));
}
void AddManyUserAsYouWant()
{
	char Answer = 'n';
	do
	{
		AddNewUser();
		cout << "User Add Successfully,do you want to add more Users? Y/N? ";
		cin >> Answer;
	} while (toupper(Answer) == 'Y');
}
void AddNewUserScreen()
{

	system("cls");
	cout << "\n----------------------------------\n";
	cout << "\t Add New User Screen\n";
	cout << "----------------------------------\n";
	cout << "Adding New User:\n\n";
	AddManyUserAsYouWant();
}
void ShowLoginScreen()
{

	cout << "\n---------------------------------\n";
	cout << "\tLogin Screen\n";
	cout << "---------------------------------\n";
	performLoginScreen();

}
void performLoginScreen()
{
	while (!FindUserbyUsernameandpassowrd(CurrentUser))
	{
		system("cls");
		cout << "\n---------------------------------\n";
		cout << "\tLogin Screen\n";
		cout << "---------------------------------\n";
		cout << "Invlaid Username/Password!\n";
	}
	ShowMainMenueScreen();
}

void Markforupdetuser(sUsers& user, vector<sUsers>& vuser)
{
	for (sUsers& u : vuser)
	{
		if (u.UserName == user.UserName)
		{
			u.MarkforUpdet = true;
			return;
		}
	}
}

void MarkforDeleteuser(sUsers& user, vector<sUsers>& vuser)
{
	for (sUsers& u : vuser)
	{
		if (u.UserName == user.UserName)
		{
			u.MarkforDelet = true;
			return;
		}
	}
}
void markfordelete(sUsers user, vector<sUsers>& vuser)
{
	for (sUsers& u : vuser)
	{
		if (u.UserName == user.UserName)
		{
			u.MarkforDelet = true;
			return;
		}
	}
}

void UpdetFile(vector<sUsers>& vuser)
{
	fstream file;
	string s1;
	file.open(UserssFileName, ios::out);
	if (file.is_open())
	{
		for (sUsers& user : vuser)
		{
			if (user.MarkforUpdet == false)
			{
				file << ConvertRecordToLineUser(user) << endl;
			}
		}
	}

}
void UpdetAfterDeleteFile(vector<sUsers>& vuser)
{
	fstream file;
	string s1;
	file.open(UserssFileName, ios::out);
	if (file.is_open())
	{
		for (sUsers& user : vuser)
		{
			if (user.MarkforDelet == false)
			{
				file << ConvertRecordToLineUser(user) << endl;
			}
		}
	}

}
void performUpdetUser()
{
	vector<sUsers>vuser = LoadUsersDatefromfile();

	sUsers user;
	string username = readUsername();
	while (!FindUserbyUsername(username, vuser, user))
	{
		cout << "User With [" << username << " ] not Found, Enter another UserName? ";
		cin >> username;
	}
	printManageuserrecord(user);
	char Answer = 'n';
	cout << "\nAre you sure you want updet this user?y/n ? ";
	cin >> Answer;
	cout << endl;
	if (toupper(Answer) == 'Y')
	{
		Markforupdetuser(user, vuser);
		UpdetFile(vuser);
		user.UserName = username;
		user.passowrd = readPassowrd();
		user.permiscons = givePermissions();
		user.MarkforUpdet = false;
		vuser = LoadUsersDatefromfile();
		AddUserFile(ConvertRecordToLineUser(user));
		cout << "\nUser Updated Successfully.\n\n";
	}
}
void performDeleteuser(vector<sUsers>&vuser)
{
	sUsers user;
	string userName = readUsername();
	while (!FindUserbyUsername(userName, vuser, user))
	{
		cout << "User With [" << userName << " ] not Found, Enter another UserName? ";
		cin >> userName;
	}
	printManageuserrecord(user);
	char Answer = 'n';
	cout << "\nAre you sure you want Delete this user?y/n ? ";
	cin >> Answer;
	cout << endl;
	if (toupper(Answer) == 'Y')
	{
		MarkforDeleteuser(user, vuser);
		UpdetAfterDeleteFile(vuser);
		cout << "\nUser Deleted Successfully.\n\n";	
	}

}
void ShowUpdetUserScreen()
{
	system("cls");
	cout << "\n----------------------------------\n";
	cout << "\t Update Users Screen\n";
	cout << "----------------------------------\n";
	performUpdetUser();
}
void ShowDeleteUserScreen()
{
	system("cls");
	vector<sUsers> vuser = LoadUsersDatefromfile();
	cout << "\n----------------------------------\n";
	cout << "\t Delete Users Screen\n";
	cout << "----------------------------------\n";
	performDeleteuser(vuser);
}
void ShowFindUserScreen()
{
	system("cls");

	cout << "\n----------------------------------\n";
	cout << "\t Find Users Screen\n";
	cout << "----------------------------------\n";
	sUsers User;
	vector<sUsers>vuser = LoadUsersDatefromfile();
	string username = readUsername();
	if (FindUserbyUsername(username, vuser, User))
	{
		printManageuserrecord(User);
	}
}

void performManageUsers(enBankUser User)
{
	sUsers user;
	switch (User)
	{
	case enBankUser::eShowlistUsers:
		printAllManagerList();
		GoBackToManageMenu();
		break;
	case enBankUser::eAddNewUser:
		AddNewUserScreen();
		GoBackToManageMenu();
		break;
	case enBankUser::eDeleteUser:
		ShowDeleteUserScreen();
		GoBackToManageMenu();
		break;
	case enBankUser::eUpdetUser:
		ShowUpdetUserScreen();
		GoBackToManageMenu();
		break;
	case enBankUser::eFindUser:
		ShowFindUserScreen();
		GoBackToManageMenu();
		break;
	case enBankUser::eMainMenu:
		ShowMainMenueScreen();
		break;

	}
}
int main()
{
	ShowLoginScreen();
	return 0;

}

