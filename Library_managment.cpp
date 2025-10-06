#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Library
{
    string id, name, author, search;
    fstream file;

public:
    void addBook();
    void showAll();
    void extractBook();
};

class LoginSystem
{
public:
    bool login();
};

bool LoginSystem::login()
{
    string username, password, user, pass;
    char role;

    cout << "Login as (A)Admin or (U)User: ";
    cin >> role;
    cin.ignore();

    cout << "Enter Username: ";
    getline(cin, username);
    cout << "Enter Password: ";
    getline(cin, password);

    ifstream input("users.txt");
    bool success = false;

    while (input >> user >> pass)
    {
        if (user == username && pass == password)
        {
            success = true;
            break;
        }
    }
    input.close();

    if (success)
    {
        cout << "\n✅ Login Successful!\n";
        if (role == 'A' || role == 'a')
            return true; // Admin
        else
            return false; // User
    }
    else
    {
        cout << "\n❌ Invalid credentials!\n";
        return false;
    }
}

void Library::addBook()
{
    cout << "\nEnter Book ID: ";
    getline(cin, id);
    cout << "Enter Book Name: ";
    getline(cin, name);
    cout << "Enter Author Name: ";
    getline(cin, author);

    file.open("bookData.txt", ios::out | ios::app);
    file << id << "*" << name << "*" << author << endl;
    file.close();
    cout << "Book added successfully!\n";
}

void Library::showAll()
{
    file.open("bookData.txt", ios::in);
    cout << "\n📚 List of Books:\n";
    cout << "-------------------------------------------------\n";
    cout << "ID\tName\t\tAuthor\n";
    cout << "-------------------------------------------------\n";

    while (getline(file, id, '*'))
    {
        getline(file, name, '*');
        getline(file, author, '\n');
        cout << id << "\t" << name << "\t\t" << author << endl;
    }
    file.close();
}

void Library::extractBook()
{
    cout << "\nEnter Book ID to Search: ";
    getline(cin, search);
    bool found = false;

    file.open("bookData.txt", ios::in);
    while (getline(file, id, '*'))
    {
        getline(file, name, '*');
        getline(file, author, '\n');
        if (search == id)
        {
            cout << "\n✅ Book Found:\n";
            cout << "ID: " << id << "\nName: " << name << "\nAuthor: " << author << endl;
            found = true;
            break;
        }
    }
    if (!found)
        cout << "❌ Book not found!\n";

    file.close();
}

int main()
{
    LoginSystem loginObj;
    Library libObj;
    bool isAdmin = loginObj.login();

    if (isAdmin)
    {
        char choice;
        cout << "\n1. Show All Books\n2. Extract Book\n3. Add Book (Admin)\n4. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case '1':
            libObj.showAll();
            break;
        case '2':
            libObj.extractBook();
            break;
        case '3':
            libObj.addBook();
            break;
        case '4':
            return 0;
        default:
            cout << "Invalid Choice!\n";
        }
    }
    else
    {
        cout << "\n--- User Menu ---\n1. Show All Books\n2. Extract Book\n3. Exit\n";
        char choice;
        cout << "Enter Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case '1':
            libObj.showAll();
            break;
        case '2':
            libObj.extractBook();
            break;
        case '3':
            return 0;
        default:
            cout << "Invalid Choice!\n";
        }
    }
}
