#pragma once
#include "Contact.h"


class PhoneBook
{
	Contact* contacts;
	int size;

public:
	PhoneBook();
	~PhoneBook();

	void AddContact(const Contact& con);
	int SearchNameInd(const char* name);
	void DeleteContact(const char* name);
	void PrintAll();

	void Save();
	void Load();
};

