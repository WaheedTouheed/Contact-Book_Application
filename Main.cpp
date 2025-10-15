#include <iostream>
#include <limits>
#include <string>
#include <conio.h>
#include "Address.h"
#include "Contact.h"
#include "ContactsBook.h"
using namespace std; 
istream& operator>>(istream& in, ContactsBook& contactsBook)
{
    string fileName;
    string first_name, last_name, mobile_number, email_address;
    string house, street, city, country;
    cin.ignore();
    cout << "Enter First Name: ";
    getline(cin, first_name);
    cout << "Enter Last Name: ";
    getline(cin, last_name);
    cout << "Enter Mobile Number: ";
    getline(cin, mobile_number);
    cout << "Enter Email Address: ";
    getline(cin, email_address);
    cout << "Enter House: ";
    getline(cin, house);
    cout << "Enter Street: ";
    getline(cin, street);
    cout << "Enter City: ";
    getline(cin, city);
    cout << "Enter Country: ";
    getline(cin, country);
    Address obj(house, street, city, country);
    Contact contact(first_name, last_name, mobile_number, email_address, &obj);
    contactsBook.add_contact(contact);
    return in;
}

void Menu()
{
    cout << "\n\t\tMenu:\n";
    cout << "1. Create a contacts list with given size\n";
    cout << "2. Add New Contact\n";
    cout << "3. Merge Duplicates\n";
    cout << "4. Store To File\n";
    cout << "5. Load From File\n";
    cout << "6. Print Contacts Sorted\n";
    cout << "7. Print Contacts\n";
    cout << "8. Search contacts\n";
    cout << "9. Display Count of Contacts\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

int main()
{
    ContactsBook contactsBook(0); // Initialize with 0 size, will be set later
    int choice;
    int size;
    string fileName;
    string first_name, last_name, mobile_number, email_address;
    string house, street, city, country;
    bool flag = true, temp = false;
    int num;
    do
    {
        system("cls"); // for clearing screen on console
        Menu();
        choice = _getch();
        cout << choice << endl;
        switch (choice)
        {
        case '1':
        {
            cout << "Enter size of contacts list: ";
            if (!(cin >> size))
            {
                cout << "Invalid input. Please enter a number.\n";
                cin.clear();                                            // used to clear error state
                cin.ignore(numeric_limits<streamsize>::max(), '\n');    // used to ignore characters in input buffer
                continue;
            }
            contactsBook = ContactsBook(size);
            cout << "Contacts list created with size " << size << endl;
            break;
        }
        case '2':
        {
            cin >> contactsBook;
            break;
        }
        case '3':
        {
            contactsBook.merge_duplicates();
            cout << "Duplicates are merged\n";
            break;
        }
        case '4':
        {
            cout << "Enter file name to store contacts : ";
            cin >> fileName;
            contactsBook.save_to_file(fileName);
            cout << "Contacts stored to file '" << fileName << "'\n";
            break;
        }
        case '5':
        {
            cout << "Enter file name to load contacts : ";
            cin >> fileName;
            contactsBook.load_from_file(fileName);
            cout << "Contacts loaded from file '" << fileName << "'\n";
            break;
        }
        case '6':
        {
            string sortChoice;
            cout << "Enter sorting choice (first_name or last_name) : ";
            cin >> sortChoice;
            contactsBook.print_contacts_sorted(sortChoice);
            break;
        }
        case '7':
        {
            cout << "\n\t\t\tPrinting Contacts :\n\n";
            contactsBook.print_contacts();
            break;
        }
        case '8':
        {
            string searchChoice;
            cout << "Enter search choice (name, address, or phone) : ";
            cin >> searchChoice;
            Contact* foundContact = nullptr;
            if (searchChoice == "name")
            {
                cin.ignore();
                cout << "Enter First Name: ";
                getline(cin, first_name);
                cout << "Enter Last Name: ";
                getline(cin, last_name);
                temp = false;
                for (int i = 0; i < contactsBook.total_contacts(); i++)
                {
                    foundContact = contactsBook.search_contact(first_name, last_name, i);
                    if (foundContact)
                    {

                        if (!temp)
                            cout << "Contact found :\n";
                        temp = true;
                        foundContact->PrintContact();
                    }
                }
                if (!temp)
                {
                    cout << "Contact Not Found \n";
                }
            }
            else if (searchChoice == "phone")
            {
                cout << "Enter Mobile Number: ";
                getline(cin, mobile_number);
                cout << "Enter Phone : ";
                cin >> mobile_number;
                temp = false;
                for (int i = 0; i < contactsBook.total_contacts(); i++)
                {
                    foundContact = contactsBook.search_contact(mobile_number, i);

                    if (foundContact)
                    {
                        if (!temp)
                            cout << "Contact found :\n";
                        temp = true;
                        foundContact->PrintContact();
                    }
                }
                if (!temp)
                {
                    cout << "Contact Not Found \n";
                }
            }
            else if (searchChoice == "address")
            {
                cin.ignore();
                cout << "Enter House: ";
                getline(cin, house);
                cout << "Enter Street: ";
                getline(cin, street);
                cout << "Enter City: ";
                getline(cin, city);
                cout << "Enter Country: ";
                getline(cin, country);
                Address obj(house, street, city, country);
                temp = false;
                for (int i = 0; i < contactsBook.total_contacts(); i++)
                {
                    foundContact = contactsBook.search_contact(obj, i);

                    if (foundContact)
                    {
                        if (!temp)
                            cout << "Contact found :\n";
                        temp = true;
                        foundContact->PrintContact();
                    }
                }
                if (!temp)
                {
                    cout << "Contact Not Found \n";
                }
            }
            else
            {
                cout << "Invalid Choice : ";
            }
            break;
        }
        case '9':
        {
            cout << "Total Contacts: " << contactsBook.total_contacts() << endl;
            break;
        }
        case '0':
        {

            cout << "Exiting program \n";
            
            flag = false;
            //num = 0;
            contactsBook.deleteAll();
            break;
        }
        default:
            cout << "Invalid choice. Please try again.\n";
        }
        system("pause");
    } while (flag);
    return 0;
}
