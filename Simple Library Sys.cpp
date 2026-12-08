//Library System
#include<iostream>
#include<string>
using namespace std;
const int Size = 200;
const int Books = 300;

void addingBooks(int& numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]);
void updatingBooks(int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]);
int  searchingBooks(int numBooks, int booksId[]);
void removingBooks(int& numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]);
void borrowingBooks(int numBooks, int booksId[], bool availability[]);
void returningBooks(int numBooks, int booksId[], bool availability[]);
void displayingBooks(int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]);
void clientMenu(string names[], int size, string pass[], int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]);
void employeeMenu(string names[], int size, string pass[], int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]);
void signUp(string names[], int& size, string pass[], int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]);
void logIn(string names[], int size, string pass[], int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]);

int main() {

	int numBooks = 2;
	int* booksId = new int[Books];

	booksId[0] = 1;
	booksId[1] = 2;

	bool* availability = new bool[Books];//(1 -> avail) - (0 -> unavail)

	availability[0] = 1;
	availability[1] = 0;

	string* booksTitle = new string[Books];

	booksTitle[0] = "Amanous";
	booksTitle[1] = "Atomic Habits";

	string* authors = new string[Books];

	authors[0] = "Hanan Lashin";
	authors[1] = "James Clear";

	int size = 4;
	string* names = new string[Size];
	string* pass = new string[Size];

	names[0] = "Eman Gomaa";pass[0] = "eman123";
	names[1] = "Esraa Ahmed";pass[1] = "123456";
	names[2] = "Shrouk Mohamed";pass[2] = "shroukm9";
	names[3] = "Mostafa Sayed";pass[3] = "m22410";

	logIn(names, size, pass, numBooks, booksId, booksTitle, authors, availability);

	delete[] booksId; delete[] availability; delete[] booksTitle; delete[] authors; delete[] names; delete[] pass;
	booksId = nullptr; availability = nullptr; booksTitle = nullptr; authors = nullptr; names = nullptr; pass = nullptr;
}

void addingBooks(int& numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]) {
	cout << "\n------------------------ADD-------------------------\n";
	if (numBooks + 1 >= Books) {
		//check if number of books exceed array size
		cout << "Error!!!!\n";
	}
	else {
		cout << "Enter Titel : ";
		string titel;
		cin.ignore();
		getline(cin, titel);
		cout << "Enter Author: ";
		string author;
		getline(cin, author);
		availability[numBooks] = 1;
		booksTitle[numBooks] = titel;
		authors[numBooks] = author;
		booksId[numBooks] = numBooks + 1;
		numBooks++;

		cout << "Added successfully.\n";
	}
}
int  searchingBooks(int numBooks, int booksId[]) {
	cout << "\n-----------------------SEARCH-----------------------\n";
	cout << "Enter ID : ";
	int id; cin >> id;
	for (int i = 0; i < numBooks; i++) {
		if (booksId[i] == id) {
			return i;
		}
	}
	return -1;
}
void removingBooks(int& numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]) {
	cout << "\n-----------------------REMOVE-----------------------\n";

	int pos = searchingBooks(numBooks, booksId);
	if (pos != -1) {
		if (pos != numBooks - 1) {
			for (int i = pos; i < numBooks - 1; i++) {
				booksId[i] = booksId[i + 1];
				booksTitle[i] = booksTitle[i + 1];
				authors[i] = authors[i + 1];
				availability[i] = availability[i + 1];
			}
		}
		else {
			booksId[pos] = 0;
			booksTitle[pos] = "";
			authors[pos] = "";
			availability[pos] = 1;
		}
		numBooks--;//remove book -> decrease num of books

		cout << "Removed successfully.\n";
	}
	else {
		cout << "This ID does not exist.\n";

	}
}
void updatingBooks(int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]) {
	cout << "\n-----------------------UPDATE-----------------------\n";

	int pos = searchingBooks(numBooks, booksId);
	if (pos != -1) {
		cout << "Enter new titel : ";
		string newTitel; cin.ignore(); getline(cin, newTitel);
		booksTitle[pos] = newTitel;
		cout << "Enter new author : ";
		string author; getline(cin, author);
		authors[pos] = author;
		cout << "Updated successfully.\n";
	}
	else {
		cout << "This ID does not exist.\n";

	}

}
void borrowingBooks(int numBooks, int booksId[], bool availability[]) {
	cout << "\n-----------------------BORROW-----------------------\n";
	int pos = searchingBooks(numBooks, booksId);

	if (pos != -1) {
		if (availability[pos] == 0) {
			cout << "this book is unavailable .\n";
		}
		else {
			availability[pos] = 0; //mark this book as unavailable
			cout << "Borrowed successfully.\n";
		}

	}
	else {
		cout << "This ID does not exist.\n";

	}
}
void returningBooks(int numBooks, int booksId[], bool availability[]) {
	cout << "\n----------------------RETURN------------------------\n";

	int pos = searchingBooks(numBooks, booksId);
	if (pos != -1) {
		if (availability[pos] == 1) {
			cout << "this book is aleardy available.\n";
		}
		else {
			availability[pos] = 1;//mark this book as available
			cout << "Returned successfully.\n";
		}
	}
	else {
		cout << "This ID does not exist.\n";

	}

}
void displayingBooks(int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]) {
	cout << "\n----------------------BOOKS-INFO--------------------\n";

	for (int i = 0; i < numBooks; i++) {
		cout << " Id : " << booksId[i] << " , Title : " << booksTitle[i] << " , Author :  " << authors[i] << " , availability status :  ";
		if (availability[i] == 0) cout << "Unavailable\n";
		else cout << "Available\n";


	}

}
void clientMenu(string names[], int size, string pass[], int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]) {
	int choice;
	do {

		cout << "\n________________________MENU________________________\n";
		cout << "1.Search Book \n";
		cout << "2.Borrow Book \n";
		cout << "3.Return Book \n";
		cout << "4.Display Books \n";
		cout << "5.Exit \n";
		cout << "Please enter your choice : ";
		cin >> choice;
		switch (choice) {
		case 1: {
			int pos = searchingBooks(numBooks, booksId);
			if (pos != -1)cout << "the position of this book : " << pos + 1 << "\n";
			else cout << "This ID does not exist. \n";
			break;
		}
		case 2:borrowingBooks(numBooks, booksId, availability);break;
		case 3:returningBooks(numBooks, booksId, availability);break;
		case 4:displayingBooks(numBooks, booksId, booksTitle, authors, availability);break;
		case 5:	cout << "__________Thank you for using Alex Library system__________\n ";break;//if choice = 6 the program ends
		default:cout << "Invalid choice\n";break;
		};
	} while (choice != 5);

}
void employeeMenu(string names[], int size, string pass[], int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]) {
	int choice;
	do {
		cout << "\n________________________MENU________________________\n";
		cout << "1.Add Book \n";
		cout << "2.Search Book \n";
		cout << "3.Remove Book \n";
		cout << "4.Update Book \n";
		cout << "5.Display Books \n";
		cout << "6.Exit \n";
		cout << "Please enter your choice : ";
		cin >> choice;
		switch (choice) {
		case 1:addingBooks(numBooks, booksId, booksTitle, authors, availability);break;
		case 2: {
			int pos = searchingBooks(numBooks, booksId);
			if (pos != -1)cout << "the position of this book : " << pos + 1 << "\n";
			else cout << "This ID does not exist. \n";
			break;
		}
		case 3:removingBooks(numBooks, booksId, booksTitle, authors, availability);break;
		case 4:updatingBooks(numBooks, booksId, booksTitle, authors, availability);break;
		case 5:displayingBooks(numBooks, booksId, booksTitle, authors, availability);break;
		case 6:	cout << "__________Thank you for using Alex Library system__________\n ";break;//if choice = 7 the program ends
		default:cout << "Invalid choice\n";break;
		};
	} while (choice != 6);
}
void signUp(string names[], int& size, string pass[], int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]) {
	cout << "\n_______________________Sign_Up______________________\n\n";

	if (size + 1 > Size) {
		cout << "Error!!!!!!\n";
	}
	else {
		string fName, lName, password;
		cout << "Enter Yout First Name : ";cin >> fName;
		cout << "Enter Yout Last Name : ";cin >> lName;
		cout << "Enter Your Password : ";
		bool found = false;
		do {
			cin >> password;
			for (int i = 0; i < size; i++) {
				if (password == pass[i]) {//check if this password is used
					found = true;
					cout << "this password is used ,Please try again \n";
					cout << "Enter Password : \n";
					break;
				}
			}

		} while (found);
		names[size] = fName + " " + lName;
		pass[size] = password;
		size++;
		logIn(names, size, pass, numBooks, booksId, booksTitle, authors, availability);
	}
}
void logIn(string names[], int size, string pass[], int numBooks, int booksId[], string booksTitle[], string authors[], bool availability[]) {
	cout << "\n___________Welcome to Alex Library system___________\n\n";

	char respons;
	cout << "Do you have an account ?(y/n)\n";
	cin >> respons;
	if (respons == 'y' || respons == 'Y') {
		bool found = false;
		string name, password;
		do {

			cout << "Enter Your full Name:\n ";
			cin.ignore();
			getline(cin, name);
			cout << "Enter Your Password :\n";
			cin >> password;

			for (int i = 0; i < size; i++) {
				if (name == names[i] && password == pass[i]) {
					found = true;
					break;
				}
			}
			if (found) {
				cout << "Login successful.\n";
				char ans;
				cout << "You Are Employee or Client (c -> Client, push any letter for Employee ) :";
				cin >> ans;
				if (ans == 'c' || ans == 'C')
					clientMenu(names, size, pass, numBooks, booksId, booksTitle, authors, availability);
				else
					employeeMenu(names, size, pass, numBooks, booksId, booksTitle, authors, availability);

			}
			else
				cout << "Incorrect name or password , please try again \n";
		} while (!found);
	}
	else {
		signUp(names, size, pass, numBooks, booksId, booksTitle, authors, availability);
	}
}

