#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "lib_sav07.h"

class cNames
{
public:
	CHAR Name[STANDARD_TEXT_LENGTH];
	LONG ID;
	LONG Nation;
	CHAR Count;

	std::string name_str_;

	static std::vector<cSavIndex> index;
	static std::vector<cNames> v;

	cNames() {}
	~cNames(void) { }

	static std::string StrFirstName(long);
	static std::string StrSecondName(long);
};