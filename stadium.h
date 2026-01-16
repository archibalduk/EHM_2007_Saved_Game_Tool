#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "city.h"
#include "lib_sav07.h"

class cStadium
{
public:
	LONG		ID;
	LONG		Capacity;
	LONG		SeatingCapacity;
	LONG		ExpansionCapacity;
	CITIES_PTR	City;
	ARENAS_PTR	NearbyStadium;
	CHAR		Name[STANDARD_TEXT_LENGTH];
	CHAR		GenderName;
	CHAR		RinkSize;
	CHAR		IceCondition;

	static unsigned short index;
	static std::vector<cStadium> v;

	cStadium() {}
	~cStadium(void) { }
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
	static std::string StrName(long);
};