#include "PhoneBook.h"
#include <iostream>
#include <cstring>
using namespace std;

PhoneBook::PhoneBook() : contacts(nullptr), size(0)
{
    cout << "PhoneBook default constructor\n";
}

PhoneBook::~PhoneBook()
{
    cout << "PhoneBook destructor\n";
    delete[] contacts;
}

void PhoneBook::AddContact(const Contact& con)
{
    Contact* NewBook = new Contact[size + 1];

    for (int i = 0; i < size; i++)
        NewBook[i] = contacts[i];

    NewBook[size] = con;

    delete[] contacts;
    contacts = NewBook;
    size++;
}

int PhoneBook::SearchNameInd(const char* name)
{
    for (int i = 0; i < size; i++)
    {
        if (contacts[i].getName() && strcmp(contacts[i].getName(), name) == 0)
            return i;
    }
    return -1;
}

void PhoneBook::DeleteContact(const char* name)
{
    int index = SearchNameInd(name);
    if (index == -1)
    {
        cout << "Contact not found!\n";
        return;
    }

    Contact* NewBook = new Contact[size - 1];

    for (int i = 0, j = 0; i < size; i++)
    {
        if (i != index)
            NewBook[j++] = contacts[i];
    }

    delete[] contacts;
    contacts = NewBook;
    size--;
}

void PhoneBook::PrintAll()
{
    if (size == 0)
    {
        cout << "Phone Book is empty.\n";
        return;
    }

    for (int i = 0; i < size; i++)
    {
        cout << "\n\tContact #" << i + 1 << ":\n";
        contacts[i].Print();
    }
}

void PhoneBook::Save()
{
    FILE* f;
    fopen_s(&f, "phonebook.bin", "wb");
    if (!f)
    {
        cout << "Cannot open file for writing!\n";
        return;
    }

    fwrite(&size, sizeof(int), 1, f);

    for (int i = 0; i < size; i++)
        contacts[i].SaveToFile(f);

    fclose(f);
    cout << "Saved successfully.\n";
}

void PhoneBook::Load()
{
    FILE* f;
    fopen_s(&f, "phonebook.bin", "rb");
    if (!f)
    {
        cout << "Cannot open file for reading!\n";
        return;
    }

    int newSize;
    fread(&newSize, sizeof(int), 1, f);

    delete[] contacts;
    size = newSize;
    contacts = new Contact[size];

    for (int i = 0; i < size; i++)
        contacts[i].LoadFromFile(f);

    fclose(f);
    cout << "Loaded successfully.\n";
}








