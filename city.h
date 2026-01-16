#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "nation.h"
#include "lib_sav07.h"

class cCity
{
public:
	DOUBLE					Latitude;
	DOUBLE					Longitude;
	LONG					ID;
	STATES_PROVINCES_PTR	State;
	NATIONS_PTR				Nation;
	CHAR					Name[ STANDARD_TEXT_LENGTH ];
	CHAR					GenderName;
	CHAR					Attraction;

	static unsigned short index;
	static std::vector<cCity> v;

	cCity() {}
	~cCity(void) { }
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
	static std::string StrName(long);
};