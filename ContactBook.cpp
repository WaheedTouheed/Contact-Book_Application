#include "ContactsBook.h"
#include <fstream>
using namespace std;
void setContacts(Contact& obj1, Contact& obj2)
{
	obj1.setFirstName(obj2.getFirstName());
	obj1.setLastName(obj2.getLastName());
	obj1.setMobileNumber(obj2.getMobileNumber());
	obj1.setEmail(obj2.getEmail());
	Address address = *(obj2.getAdress());
	obj1.setAddress(address);
}
void ContactsBook::add_contact(const Contact& contact)
{
	if (full())
	{
		resize_list();
	}
	Contact obj = Contact(contact);
	obj.PrintContact();
	setContacts(contacts_list[contacts_count], obj);
	contacts_count++;
}
int ContactsBook::total_contacts()
{
	return contacts_count;
}
bool ContactsBook::full()
{
	if (size_of_contacts <= contacts_count)
	{
		return true;
	}
	{
		return false;
	}
}

void ContactsBook::resize_list()
{
	if (size_of_contacts != 0)
	{
		size_of_contacts *= 2;
		Contact* newPtr = new Contact[size_of_contacts];
		for (int i = 0; i < contacts_count; i++)
		{
			setContacts(newPtr[i], contacts_list[i]);
		}
		delete[] contacts_list;//to avoid memory leak 
		contacts_list = newPtr;
		newPtr = nullptr;
	}
	else
	{
		size_of_contacts = 1;
		contacts_list = new Contact[size_of_contacts];
	}
}

Contact* ContactsBook::search_contact(std::string first_name, std::string last_name, int index)
{
	if (contacts_list[index].getFirstName() == first_name && contacts_list[index].getLastName() == last_name)
	{
		return (contacts_list + index);
	}
	return nullptr;
}

Contact* ContactsBook::search_contact(std::string phone, int index)
{

	if (contacts_list[index].getMobileNumber() == phone)
	{
		return (contacts_list + index);
	}
	return nullptr;
}

Contact* ContactsBook::search_contact(const Address& address, int index)
{

	if ((contacts_list[index].getAdress())->equals(address))
	{
		return (contacts_list + index);
	}
	return nullptr;
}

ContactsBook::ContactsBook(int size_of_list)
{
	contacts_list = new Contact[size_of_list];
	contacts_count = 0;
	size_of_contacts = size_of_list;
     cout << size_of_list <<endl;
}
Contact* ContactsBook::copy()
{
	Contact* newPtr = new Contact[contacts_count];
	for (int i = 0; i < contacts_count; i++)
	{
		setContacts(newPtr[i], contacts_list[i]);
	}
	return newPtr;
}
void ContactsBook::print_contacts_sorted(std::string choice)
{
	Contact* temp = copy();

	sort_contacts_list(temp, choice);
	cout << "\t\t\tContacts In Sorted Format : \n";
	for (int i = 0; i < contacts_count; i++)
	{
		temp[i].PrintContact();
	}
}
void ContactsBook::sort_contacts_list(Contact* contacts_list, std::string choice)
{
	if (choice == "first_name")
	{
		for (int i = 0; i < contacts_count; i++)
		{
			for (int j = 0; j < contacts_count; j++)
			{
				if (((contacts_list[i].getFirstName())[0]) < ((contacts_list[j].getFirstName())[0]))
				{
					Contact temp;
					setContacts(temp, contacts_list[i]);
					setContacts(contacts_list[i], contacts_list[j]);
					setContacts(contacts_list[j], temp);
				}
			}
		}
	}
	else
	{
		for (int i = 0; i < contacts_count; i++)
		{
			for (int j = 0; j < contacts_count; j++)
			{
				if (((contacts_list[i].getLastName())[0]) < ((contacts_list[j].getLastName())[0]))
				{
					Contact temp;
					setContacts(temp, contacts_list[i]);
					setContacts(contacts_list[i], contacts_list[j]);
					setContacts(contacts_list[j], temp);
				}
			}
		}
	}
}
void ContactsBook::deleteAll()
{
	for (int i = 0; i < contacts_count; i++)
	{
		Address* ptr = (contacts_list[i].getAdress());
		delete ptr;
	}
	delete contacts_list;
}
void ContactsBook::deleteContact(int index)
{
	Contact* newPtr = new Contact[contacts_count];
	int j = 0;
	for (int i = 0; i < contacts_count - 1; i++)
	{
		if (index == j)
		{
			j++;
		}
		setContacts(newPtr[i], contacts_list[j]);
		j++;
	}
	deleteAll();
	contacts_list = newPtr;
	newPtr = nullptr;
	contacts_count--;
}
void ContactsBook::print_contacts()
{
	for (int i = 0; i < contacts_count; ++i)
	{
		std::cout << "\n\t\tContact " << i + 1 << ":\n\n";
		contacts_list[i].PrintContact();
	}
}
void ContactsBook::merge_duplicates()
{
	int count = 0;
	bool flag = false;
	int* arr = nullptr;
	for (int i = 0; i < contacts_count; i++)
	{
		flag = false;
		for (int j = i + 1; j < contacts_count; j++)
		{
			if (contacts_list[i].equals(contacts_list[j]))
			{
				cout << "duplicate : found \n";
				deleteContact(j);
				j--;
				flag = true;
			}
		}
		if (flag)
		{
			count++;
			if (count == 1)
			{
				arr = new int[count];
				arr[0] = i;
			}
			else
			{
				int* newptr = new int[count];
				for (int k = 0; k < count - 1; k++)
				{
					newptr[k] = arr[k];
				}
				newptr[count - 1] = i;
				delete[] arr;
				arr = newptr;
				newptr = nullptr;
			}
		}
	}
	cout << "Total Merged Contacts : " << count <<endl;
	for (int i = 0; i < count; i++)
	{
		contacts_list[arr[i]].PrintContact();
	}
	delete[] arr;
}

void ContactsBook::load_from_file(std::string file_name)
{
	ifstream handler(file_name);
	if (!handler)
	{
		cout << "Error: Unable to open file: " << file_name <<endl;
	}
	else
	{
		if (size_of_contacts != 0)
		{
			delete[] contacts_list;
		}
		handler >> contacts_count;
		size_of_contacts = contacts_count;
		contacts_list = new Contact[size_of_contacts];
		handler.ignore();
		for (contacts_count = 0; contacts_count < size_of_contacts;)
		{
			string first_name, last_name, mobile_number, email_address;
			string house, street, city, country;
			getline(handler, first_name);
			getline(handler, last_name);
			getline(handler, mobile_number);
			getline(handler, email_address);
			getline(handler, house);
			getline(handler, street);
			getline(handler, city);
			getline(handler, country);
			Address address(house, street, city, country);
			Contact contact(first_name, last_name, mobile_number, email_address, &address);
			add_contact(contact);
		}
		handler.close();
	}
}

void ContactsBook::save_to_file(std::string file_name)
{
	ofstream handler(file_name);
	if (!handler)
	{
		cout << "Error: Unable to create file: " << file_name <<endl;
	}
	else
	{
		handler << contacts_count << std::endl;

		for (int i = 0; i < contacts_count; ++i)
		{
			handler << contacts_list[i].getFirstName() <<endl;
			handler << contacts_list[i].getLastName() <<endl;
			handler << contacts_list[i].getMobileNumber() <<endl;
			handler << contacts_list[i].getEmail() << std::endl;
			handler << contacts_list[i].getAdress()->getHouse() <<endl;
			handler << contacts_list[i].getAdress()->getStreet() <<endl;
			handler << contacts_list[i].getAdress()->getCity() << endl;
			handler << contacts_list[i].getAdress()->getCountry() <<endl;
		}
		handler.close();
	}
}
ContactsBook::~ContactsBook()
{
	cout << "Destructor is called : ";
	/*if (size_of_contacts != 0)
	{
		delete[] contacts_list;
	}*/
}