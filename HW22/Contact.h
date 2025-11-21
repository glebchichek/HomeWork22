#pragma once
#include <cstring>
#include <cstdio>

class Contact {
	char* FullName;
	long HomeNumber;
	long WorkNumber;
	long MobileNumber;
	char* ExtraInfo;
public:
	Contact();
	
	Contact(const char* FName, long HNumber, long WNumber, long MNumber, const char* EInfo);
	

	Contact(const Contact& obj);
	Contact& operator=(const Contact& obj);

	~Contact();

	const char* getName() { return FullName; }

	void Print();

	void SaveToFile(FILE* f);

	void LoadFromFile(FILE* f);
};


