#pragma once
#ifndef BASIC_LIB
#define BASIC_LIB
#include <iostream>
#include <string>
#endif // !BASIC_LIB
#include "Address.h"
using namespace std;
class Contact
{
private:
	string first_name;
	string last_name;
	string mobile_number;
	string email_address;
	Address* address;

public:
	bool equals(Contact contact);
	Contact* copy_contact() const;
	Contact* copy_contact(const Contact obj) const;//additional function
	bool numcheck(std::string num);//addition
	Contact() {}
	Contact(string first_name, string last_name, string mobile_number, string email_address, Address* address);
	Contact(const Contact& obj);
	void setFirstName(string first_name);
	void setLastName(string last_name);
	void setMobileNumber(string mobile_number);
	void setEmail(string email_address);
	void setAddress(Address& address);
	string getFirstName();
	string getLastName();
	string getMobileNumber();
	string getEmail();
	Address* getAdress();
	void PrintContact();
};
