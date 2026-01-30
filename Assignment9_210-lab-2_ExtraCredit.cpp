//***************************************************************************************
//Description: Assignment 9 - this program exhibits several functions using a singly
// linked list
//Name: Gabriel Marquez
//Student ID: 1699206
//COMSC-165-5098
//***************************************************************************************

#include <iostream>
using namespace std;

struct entry
{
	int number;
	entry* next;
};

char displayMenu();
void displayList(entry*);
bool checkForDuplicates(entry*, int);
void addNode(entry* &head);
void deleteNode(entry*& head);
void search(entry*);

int main()
{
	entry* head = nullptr;
	char choice = displayMenu();

	while (choice != 'E')
	{
		switch (choice)
		{
			case 'A': addNode(head); break;
			case 'B': deleteNode(head); break;
			case 'C': search(head); break;
			case 'D': displayList(head); break;
			default: if (choice != 'E') cout << "Invalid choice, try again\n";
		}
		choice = displayMenu();
	}
	cout << "Goodbye" << endl;
	return 0;
}

char displayMenu()
{
	char choice;

	cout << "A. add a number, B. delete a number, C. search for a number, ";
	cout << "D. display the whole list of numbers, E. exit\n" << endl;
	cin >> choice;
	return toupper(choice);
}

bool checkForDuplicates(entry* head, int value)
{
	entry* cur = head;
	bool isDupe = false;

	while (cur != nullptr)
	{
		if (cur->number == value)
		{
			isDupe = true;
			return isDupe;
		}
		cur = cur->next;
	}
	return isDupe;
}

void addNode(entry*& head)
{
	int value;
	entry* curr;
	entry* prev;
	entry* newNode;

	cout << "Enter the value you would like to add" << endl;
	cin >> value;

	if (checkForDuplicates(head, value))
		cout << "Duplicate number. Not added into the list" << endl;
	else
	{
		newNode = new entry;
		newNode->number = value;
		newNode->next = nullptr;

		if (head == nullptr)
			head = newNode;
		else
		{
			prev = nullptr;
			curr = head;

			while (curr != nullptr && curr->number < value)
			{
				prev = curr;
				curr = curr->next;
			}
			if (prev == nullptr)
			{
				newNode->next = head;
				head = newNode;
			}
			else
			{
				newNode->next = curr;
				prev->next = newNode;
			}
		}
	}
}

void deleteNode(entry*& head)
{
	int value;
	entry* curr;
	entry* prev;

	if (head == nullptr)
		cout << "List is empty. Nothing to be deleted" << endl;
	else
	{
		cout << "Enter the value you want to be deleted" << endl;
		cin >> value;
		curr = head;
		prev = nullptr;

		while (curr != nullptr && curr->number != value)
		{
			prev = curr;
			curr = curr ->next;
		}
		if (curr == nullptr)
			cout << "Value is not in the list" << endl;
		else if (prev == nullptr)
		{
			head = head->next;
			delete curr;
		}
		else
		{
			prev->next = curr->next;
			delete curr;
		}
	}
}

void displayList(entry* head)
{
	entry* curr = head;
	if (head == nullptr)
	{
		cout << "List empty" << endl;
		return;
	}

	while (curr != nullptr)
	{
		cout << curr->number << " ";
		curr = curr->next;
	}
	cout << endl << endl;
}

void search(entry* head)
{
	int value;
	entry* cur;
	cout << "Enter a value to be searched for" << endl;
	cin >> value;

	cur = head;
	while (cur != nullptr && cur->number != value)
		cur = cur->next;

	if (cur != nullptr)
		cout << "The value is in the list" << endl;
	else
		cout << "The value is not in the list" << endl;
}