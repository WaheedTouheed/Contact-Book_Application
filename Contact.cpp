#include "Contact.h"
using namespace std;
bool Contact::numcheck(string num)
{
	if (num.length() != 11)
	{
		return false;
	}
	string str = "1234567890";
	bool flag;
	for (int i = 0; num[i] != '\0'; i++)
	{
		flag = false;
		for (int j = 0; j < 10; j++)
		{
			if (num[i] == str[j])
			{
				//logic to check that there must be only numeric values in the intered string 
				flag = true;
				j = 10;
			}
		}
		if (!flag)
		{
			return flag;
		}
	}
	return flag;
}
Contact::Contact(string first_name, string last_name,string mobile_number, string email_address, Address* address)
{
	this->first_name = first_name;
	this->last_name = last_name;
	this->mobile_number = mobile_number;
	this->email_address = email_address;
	this->address = new Address(*address);
}
void Contact::setFirstName(string first_name)
{
	while (first_name.length() == 0)//check untill the length is greater than one
	{
		cout << "Invalid Name .Please try again : ";
		getline(std::cin, first_name);
	}
	this->first_name = first_name;
}
void Contact::setLastName(string last_name)
{
	while (last_name.length() == 0)
	{
		cout << "Invalid Name .Please try again : ";
		getline(cin, last_name);
	}
	this->last_name = last_name;
}
void Contact::setMobileNumber(string mobile_number)
{
	while (!numcheck(mobile_number))
	{
		cout << "Invlaid Number .Try Again : ";
		getline(std::cin, mobile_number);
	}
	this->mobile_number = mobile_number;
}
void Contact::setEmail(string email_address)
{
	while (email_address.length() == 0)
	{
		std::cout << "Invalid : Input : \n";
	}
	this->email_address = email_address;
}
void Contact::setAddress(Address& address)
{
	this->address = new Address;//allocate dynamic memory
	this->address->setHouse(address.getHouse());
	this->address->setStreet(address.getStreet());
	this->address->setCity(address.getCity());
	this->address->setCountry(address.getCountry());
}
std::string Contact::getFirstName()
{
	return this->first_name;
}
std::string Contact::getLastName()
{
	return this->last_name;
}
std::string Contact::getMobileNumber()
{
	return this->mobile_number;
}
std::string Contact::getEmail()
{
	return this->email_address;
}
Address* Contact::getAdress()
{
	return (this->address);
}
bool Contact::equals(Contact contact)
{
	if (this->first_name == contact.first_name && this->last_name == contact.last_name && this->mobile_number == contact.mobile_number && this->email_address == contact.email_address && address->equals(*(contact.address)))
	{
		return true;
	}
	return false;
}
Contact::Contact(const Contact& obj)//copy constructor 
{
	this->first_name = obj.first_name;
	this->last_name = obj.last_name;
	this->mobile_number = obj.mobile_number;
	this->email_address = obj.email_address;
	Address obj1 = obj.address->copy_address();
	this->address = new Address(obj1);
}
Contact* Contact::copy_contact() const
{
	Contact* ptr = new Contact(*this);
	return ptr;
}
void Contact::PrintContact()
{
	cout << "Name : " << first_name << " " << last_name <<endl;
	cout << "Mobile Number : " << mobile_number <<endl;
	cout << "Email : " << email_address <<endl;
	address->print_address();
}
