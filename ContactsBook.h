#pragma once
#include "Address.h"
#include "Contact.h"
#include <iostream>
#ifndef BASIC_LIB
#define BASIC_LIB
#include <string>
using namespace std;
#endif // !BASIC_LIB
class ContactsBook
{
private:
	Contact* contacts_list; // array of contacts
	int size_of_contacts;	// storage limit
	int contacts_count;		// total contacts currently stored, next contact will be
							// stored at this count plus 1 index
public:
	void add_contact(const Contact& contact);
	int total_contacts();
	void print_contacts();
	Contact* search_contact(string first_name, string last_name, int index);
	Contact* search_contact(string phone, int index);
	Contact* search_contact(const Address& address, int index);
	ContactsBook(int size_of_list);
	void print_contacts_sorted(string choice); // Only two choices first_name or last_name
	void merge_duplicates();
	// Implement this function that finds and merges all the duplicates
	// Duplicate means exact equal, this means if

	/*
	 *  This function loads contacts from the given file (see details in ContactsBook.cpp)
	 */
	void deleteAll();
	void deleteContact(int index);
	void load_from_file(string file_name);
	void save_to_file(string file_name);
	Contact* copy();
	friend iostream& operator>>(iostream& in, ContactsBook& obj);
	~ContactsBook();

private:
	bool full();
	void resize_list();
	void sort_contacts_list(Contact* contacts_list, string choice);
};
