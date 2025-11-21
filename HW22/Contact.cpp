#include "Contact.h"
#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;

Contact::Contact()
	: FullName(nullptr), ExtraInfo(nullptr),
	HomeNumber(111111111),
	WorkNumber(111111111),
	MobileNumber(111111111)
{
	cout << "Default constructor\n";
}

Contact::Contact(const char* FName, long HNumber, long WNumber, long MNumber, const char* EInfo)
	: HomeNumber(HNumber), WorkNumber(WNumber), MobileNumber(MNumber)
{
	FullName = new char[strlen(FName) + 1];
	strcpy_s(FullName, strlen(FName) + 1, FName);

	ExtraInfo = new char[strlen(EInfo) + 1];
	strcpy_s(ExtraInfo, strlen(EInfo) + 1, EInfo);

	cout << "Constructor with params\n";
}

Contact::Contact(const Contact& obj)
	: HomeNumber(obj.HomeNumber),
	WorkNumber(obj.WorkNumber),
	MobileNumber(obj.MobileNumber)
{
	FullName = new char[strlen(obj.FullName) + 1];
	strcpy_s(FullName, strlen(obj.FullName) + 1, obj.FullName);

	ExtraInfo = new char[strlen(obj.ExtraInfo) + 1];
	strcpy_s(ExtraInfo, strlen(obj.ExtraInfo) + 1, obj.ExtraInfo);

	cout << "Copy constructor\n";
}

Contact& Contact::operator=(const Contact& obj)
{
	if (this == &obj)
		return *this;

	delete[] FullName;
	delete[] ExtraInfo;

	HomeNumber = obj.HomeNumber;
	WorkNumber = obj.WorkNumber;
	MobileNumber = obj.MobileNumber;

	FullName = new char[strlen(obj.FullName) + 1];
	strcpy_s(FullName, strlen(obj.FullName) + 1, obj.FullName);

	ExtraInfo = new char[strlen(obj.ExtraInfo) + 1];
	strcpy_s(ExtraInfo, strlen(obj.ExtraInfo) + 1, obj.ExtraInfo);

	return *this;
}

Contact::~Contact()
{
	cout << "Destr start\n";
	delete[] FullName;
	delete[] ExtraInfo;
	cout << "Destr end\n";
}

void Contact::Print()
{
	cout << "Full name: " << (FullName ? FullName : "None") << endl;
	cout << "Home number: " << HomeNumber << endl;
	cout << "Work number: " << WorkNumber << endl;
	cout << "Mobile number: " << MobileNumber << endl;
	cout << "Extra info: " << (ExtraInfo ? ExtraInfo : "None") << endl;
}

void Contact::SaveToFile(FILE* f)
{
	size_t len;

	len = strlen(FullName);
	fwrite(&len, sizeof(size_t), 1, f);
	fwrite(FullName, sizeof(char), len + 1, f); 

	len = strlen(ExtraInfo);
	fwrite(&len, sizeof(size_t), 1, f);
	fwrite(ExtraInfo, sizeof(char), len + 1, f);

	fwrite(&HomeNumber, sizeof(long), 1, f);
	fwrite(&WorkNumber, sizeof(long), 1, f);
	fwrite(&MobileNumber, sizeof(long), 1, f);
}

void Contact::LoadFromFile(FILE* f)
{
	size_t len;

	delete[] FullName;
	delete[] ExtraInfo;

	fread(&len, sizeof(size_t), 1, f);
	FullName = new char[len + 1];
	fread(FullName, sizeof(char), len + 1, f);

	fread(&len, sizeof(size_t), 1, f);
	ExtraInfo = new char[len + 1];
	fread(ExtraInfo, sizeof(char), len + 1, f);

	fread(&HomeNumber, sizeof(long), 1, f);
	fread(&WorkNumber, sizeof(long), 1, f);
	fread(&MobileNumber, sizeof(long), 1, f);
}


