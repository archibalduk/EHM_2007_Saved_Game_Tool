#pragma once

#include <fstream>
#include <vector>

#include "club_comp.h"
#include "nation.h"
#include "lib_sav07.h"

class cHostCountry
{
public:
	int Comp;
	short Year;
	int Host_1;
	int Host_2;
	char Unk1[20];

	static unsigned short index;
	static std::vector<cHostCountry> v;

	cHostCountry() {}
	~cHostCountry(void) { }
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
};