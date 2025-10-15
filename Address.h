#pragma once
#include <iostream>
#include <string>
using namespace std;
class Address
{
private:
	string house;
	string street;
	string city;
	string country;

public:
	bool equals(const Address& address);
	Address()
	{
	}
	void print_address();
	Address copy_address();
	Address(const Address& obj);
	Address(string house, string street,string city,string country);
	void setHouse(string house);
	void setStreet(string street);
	void setCity(string city);
	void setCountry(string country);
	string getHouse();
	string getStreet();
    string getCity();
	string getCountry();
};
