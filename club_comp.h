#pragma once

#include <fstream>
#include <vector>

#include "nation.h"
#include "lib_sav07.h"

class cClubComp
{
public:
	LONG			ID;
	CONTINENTS_PTR	Continent;
	NATIONS_PTR		Nation;
	COLOURS_PTR		ForegroundColour;
	COLOURS_PTR		BackgroundColour;
	COLOURS_PTR		TrimColour;
	CHAR			NameSixLetter[ SIX_LETTER_TEXT_LENGTH ];
	CHAR			GenderNameShort;
	CHAR			Scope;
	SHORT			Reputation; 
	CHAR			Name[STANDARD_TEXT_LENGTH];
	CHAR			NameShort[SHORT_TEXT_LENGTH];
	CHAR			PlayoffTrophyName[ STANDARD_TEXT_LENGTH ];
	CHAR			RegularSeasonTrophyName[ STANDARD_TEXT_LENGTH ];
	CHAR			PlayoffTrophyGender;
	CHAR			RegularSeasonTrophyGender;
	CHAR			Selected;
	CHAR			GenderName;
	CHAR			UpperAgeLimit;

	static std::vector<cSavIndex> index;
	static std::vector<cClubComp> v;

	cClubComp() {}
	~cClubComp(void) { }
	void CSV(std::stringstream &, const char &);
	std::string StrSelected();

	static void ExportCSV();
	static std::string StrCompName(long);
	static void WriteData();
};