#include <iostream>
#include "PhoneBook.h"
#include "Contact.h"
using namespace std;

int main() {

    PhoneBook pb;

    int choice;

    while (true) {
        cout << "\n\tPHONEBOOK MENU\n";
        cout << "1. Add contact\n";
        cout << "2. Delete contact\n";
        cout << "3. Search contact\n";
        cout << "4. Show all\n";
        cout << "5. Save\n";
        cout << "6. Load\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        cin.ignore();
        if (choice == 1) {
            char name[100], info[200];
            long h, w, m;

            cout << "Name: ";
            cin.getline(name, 100);

            cout << "Home: ";
            cin >> h;

            cout << "Work: ";
            cin >> w;

            cout << "Mobile: ";
            cin >> m;

            cin.ignore();
            cout << "Extra info: ";
            cin.getline(info, 200);

            pb.AddContact(Contact(name, h, w, m, info));
        }
        else if (choice == 2) {
            char name[100];
            cout << "Enter name to delete: ";
            cin.getline(name, 100);
            pb.DeleteContact(name);
        }
        else if (choice == 3) {
            char name[100];
            cout << "Enter name to search: ";
            cin.getline(name, 100);

            int index = pb.SearchNameInd(name);
            if (index == -1) cout << "Not found!\n";
            else cout << "Found!\n";
        }
        else if (choice == 4) {
            pb.PrintAll();
        }
        else if (choice == 5) {
            pb.Save();
            cout << "Saved!\n";
        }
        else if (choice == 6) {
            pb.Load();
            cout << "Loaded!\n";
        }
        else if (choice == 0) break;
    }
}