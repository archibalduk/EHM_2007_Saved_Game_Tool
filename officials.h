#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "club_comp.h"
#include "names.h"
#include "nation.h"
#include "lib_sav07.h"

class cOfficials
{
public:
	LONG			ID;
	CHAR_PTR		FirstName;
	CHAR_PTR		SecondName;
	NATIONS_PTR		Nation;
	CITIES_PTR		City;
	CLUB_COMPS_PTR	ClubCompetition;
	SHORT			YearOfBirth;
	SHORT			CurrentAbility;
	SHORT			PotentialAbility;
	SHORT			Reputation;
	SI_DATE			DateOfBirth;
	CHAR			AllowingRoughness;
	CHAR			Discipline;
	CHAR			ImportantMatches;
	CHAR			Pressure;
	CHAR			Refereeing;
	CHAR			SkatingLine;
	CHAR			AllowingInterference;

	static unsigned short index;
	static std::vector<cOfficials> v;

	cOfficials() {}
	~cOfficials(void) { }
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
};