#include "Address.h"
using namespace std;
Address::Address(string house, string street, string city, string country)
{
	this->house = house;
	this->street = street;
	this->city = city;
	this->country = country;
}
void Address::setHouse(string house)
{
	this->house = house;
}
void Address::setStreet(string street)
{
	this->street = street;
}
void Address::setCity(string city)
{
	this->city = city;
}
void Address::setCountry(string country)
{
	this->country = country;
}
string Address::getHouse()
{
	return this->house;
}
string Address::getStreet()
{
	return this->street;
}
string Address::getCity()
{
	return this->city;
}
string Address::getCountry()
{
	return this->country;
}
bool Address::equals(const Address& address)
{
	if (this->house == address.house && this->street == address.street && this->city == address.city && this->country == address.country)
	{
		return true;
	}
	return false;
}
void Address::print_address()
{
   cout << "Address : " << house << " " << street << " " << city << " , " << country <<endl;
}
Address Address::copy_address()
{
	Address obj(*this);
	return obj;
}
Address::Address(const Address& obj)
{
	this->house = obj.house;
	this->street = obj.street;
	this->city = obj.city;
	this->country = obj.country;
}