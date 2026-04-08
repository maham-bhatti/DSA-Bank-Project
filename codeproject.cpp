#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
using namespace std;

struct Account{
string AccNumber;
string Name;
string password;
double balance;
Account* next;
};

class BankManagmentSystem{
	private:
		Account* head;
		
		string datafile;
    public: 
     BankManagmentSystem():head(NULL),datafile("accounts.txt"){}
     
     void addAccount(){
     	Account* newaccount= new Account;
     	cout<<"Enter Account Number: ";
     	cin>>newaccount->AccNumber;
     	if(isAccountNumberUnique(newaccount->AccNumber)){
     		cout<<"Enter Name: ";
     		cin.ignore();
     		getline(cin,newaccount->Name);
     		cout<<"Set Password: ";
     		cin>>newaccount->password;
     		cout<<"Enter Initial Balance: ";
     		cin>>newaccount->balance;
     		
     		newaccount->next=NULL; 
     		if(head==NULL){
     			head=newaccount;
			 }
			 else{
			 	Account* current=head;
			 	while(current->next!=NULL){
			 		current=current->next;
				 }
				 current->next=newaccount;
			 }
			 cout<<"\nAccount Added Successfully!"<<endl;
     		//save accounts to file
     		saveAccountsToFile();
		 }
		 else{
		 	cout<<"\n Account number already exists.please enter a unique Account number. "<<endl;
		 delete newaccount; // free space for the invalid account	
		 }
	 }
	 bool isAccountNumberUnique(const string& AccNumber){
	 	Account* current=head;
	 	while(current!=NULL){
	 		if(current->AccNumber==AccNumber){
	 			return false; // account already exists
			 }
			 current=current->next;
		 }
		 return true; // account number is unique
	 }
	 
	 Account* findAccount(const string& AccNumber,const string& password){
	 	Account* current=head;
	 	while(current!=NULL){
	 		if(current->AccNumber==AccNumber && current->password==password){
	 			return current; //account found with matching password and accnumber
			 }
			 current=current->next;
		 }
		 return NULL; // account not found
	 }
	 void searchAccount(){
	 	string accountNumber;
	 	cout<<"Enter Account Number: ";
	 	cin>>accountNumber;
	 	
	 	string password;
	 	cout<<"Enter Password: ";
	 	cin>>password;
	 	Account* account=findAccount(accountNumber,password);
	 	if(account!=NULL){
	 		cout<<"\n Account Number: "<<account->AccNumber<<endl;
	 		cout<<"\n Name: "<<account->Name<<endl;
			 	cout<<"\n Account Balance: "<<account->balance<<endl;	
		 }
		 else{
		 	cout<<"\nAccount not found or Invalid password! ";
		 }
	 }
	 void deposit(){
	 	string accountNumber;
	 	cout<<"Enter Account Number: ";
	 	cin>>accountNumber;
	 	
	 	string password;
	 	cout<<"Enter Password: ";
	 	cin>>password;
	 	
	 		Account* account=findAccount(accountNumber,password);
	 	if(account!=NULL){
		 double Amount;
		 cout<<"Enter Amount to deposit: ";
		 cin>>Amount;
		 account->balance+=Amount;
		 cout<<"\n Deposit successful!"<<endl;
		 saveAccountsToFile();
		 }
		 else{
		 	cout<<"\nAccount not found or Invalid password!";
		 }
	 }
	 void Withdraw(){
	 	 	string accountNumber;
	 	cout<<"Enter Account Number: ";
	 	cin>>accountNumber;
	 	
	 	string password;
	 	cout<<"Enter Password: ";
	 	cin>>password;
	 		Account* account=findAccount(accountNumber,password);
	 	if(account!=NULL){
	 		 double Amount;
		 cout<<"Enter Amount to Withdarw: "<<endl;
		 cin>>Amount;
		 
		 if(account->balance>=Amount){
		 	account->balance-=Amount;
		 	cout<<"Withdarwal Successful! "<<endl;
		 	
		 	saveAccountsToFile();
		 }
		 else{
		 	cout<<"\nInsufficient balance!"; 
		 }
	 }
	 else{
	 	cout<<"\nAccount not found or Invalid password!";
	 }
}
void displayAccounts(){
	Account* current=head;
	cout<<"\n=== All Accounts === "<<endl;
		while(current!=NULL){
	 		cout<<"\n Account Number: "<<current->AccNumber<<endl;
	 		cout<<"\n Name: "<<current->Name<<endl;
			 	cout<<"\n Account Balance: "<<current->balance<<endl;
			 	current=current->next;
       }  
       cout<<endl;
   }
   void saveAccountsToFile(){
   	Account* current=head;
   	ofstream outputFile(datafile.c_str()); //convert string to char
   	if(outputFile.is_open()){
   		while(current!=NULL){
   			outputFile<<current->AccNumber<<","<<current->Name<<","<<current->password<<","<<current->balance<<endl;
   			current=current->next;
		   }
		   outputFile.close();
	
	   }
   	else{
   		cout<<"\nError: Unable to open file for writing"<<endl;
	   }
   }
   void loadAccountsFromFile(){
   	Account* current=head;
   	ifstream inputFile(datafile.c_str()); //convert string to char
   		if(inputFile.is_open()){
   			string line;
   			while(getline(inputFile,line)){
   				stringstream ss(line);
   				string accountNumber,name,password;
   				double balance;
   				
   				getline(ss,accountNumber,',');
   				getline(ss,name,',');
   				getline(ss,password,',');
   				ss>>balance;
   				Account* newAccount=new Account;
   				newAccount->AccNumber=accountNumber;
   				newAccount->Name=name;
   				newAccount->password=password;
   				newAccount->balance=balance;
   				newAccount->next=NULL;
   					if(head==NULL){
     			head=newAccount;
			 }
			 else{
			 	
			 	while(current->next!=NULL){
			 		current=current->next;
				 }
				 current->next=newAccount;
			 }
			   }
			   inputFile.close();
			   cout<<"\nAccounts loaded from file"<<datafile<<endl;
		   }
		   else{
		   	cout<<"\nError: Unable to open file for reading"<<endl;
		   }
   }
   void Menu(){
   	loadAccountsFromFile();
   	int choice;
   	while(true){
   		cout<<"\n=== Bank Managment System ==="<<endl;
   		cout<<"1.Add Account"<<endl;
   		cout<<"2.Search Account"<<endl;
   		cout<<"3.Deposit Funds"<<endl;
   		cout<<"4.Withdraw Funds"<<endl;
   		cout<<"5.Display All Accounts"<<endl;
   		cout<<"6.Exit"<<endl;
   		cout<<"Enter Your Choice: "<<endl;
   		cin>>choice;
   		switch(choice){
   			case 1:
   				addAccount();
   				break;
   			case 2:
   				searchAccount();
   				break;
			case 3:
   				deposit();
   				break;
			case 4:
   				Withdraw();
   				break;
			case 5:
   				displayAccounts();
   				break;
			case 6:
   				return;
   				
			default:
   				cout<<"Invalid choice! ";
   				   	   	   	   	   	
		   }
	   }
   }
};
int main(){
	BankManagmentSystem BankManagmentSystem;
	BankManagmentSystem.Menu();
	return 0;
}



















