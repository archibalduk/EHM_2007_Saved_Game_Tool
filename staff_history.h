#pragma once

#include <fstream>
#include <vector>

#include "club.h"
#include "lib_sav07.h"

class cStaffHistory
{
public:
	SI_DATE DateOfGame;
	char Unk1[3];
	int Club;
	char Unk2[40];

	static unsigned short index;
	static std::vector<cStaffHistory> v;

	cStaffHistory() {}
	~cStaffHistory(void) { }
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
};