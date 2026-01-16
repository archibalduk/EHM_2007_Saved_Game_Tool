#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "lib_sav07.h"

class cNation
{
public:
	DOUBLE			IIHFRankingScore;
	DOUBLE			IIHFRankingScore98;
	DOUBLE			IIHFRankingScore99;
	DOUBLE			IIHFRankingScore00;
	DOUBLE			IIHFRankingScore01;
	DOUBLE			IIHFRankingScore02;
	DOUBLE			IIHFRankingScore03;
	CHAR			JnrFinalPosition01;
	CHAR			JnrFinalPosition02;
	CHAR			JnrFinalPosition03;
	CHAR			MenFinalPosition01;
	CHAR			MenFinalPosition02;
	CHAR			MenFinalPosition03;
	LONG			ID;
	LONG			NumberStaff;
	CONTINENTS_PTR	Continent;
	CITIES_PTR		CapitalCity;
	ARENAS_PTR		NationalStadium;
	COLOURS_PTR		ForegroundColour1;
	COLOURS_PTR		BackgroundColour1;
	COLOURS_PTR		TrimColour1;
	COLOURS_PTR		ForegroundColour2;
	COLOURS_PTR		BackgroundColour2;
	COLOURS_PTR		TrimColour2;
	COLOURS_PTR		ForegroundColour3;
	COLOURS_PTR		BackgroundColour3;
	COLOURS_PTR		TrimColour3;
	NATIONS_PTR		Rivals1;
	NATIONS_PTR		Rivals2;
	NATIONS_PTR		Rivals3;
	CHAR			NameThreeLetter[ THREE_LETTER_TEXT_LENGTH ];
	SHORT			NumberClubs;
	SHORT			Reputation;
	CHAR			Name[ STANDARD_TEXT_LENGTH ];
	CHAR			NameShort[ SHORT_TEXT_LENGTH ];
	CHAR			NameNationality[ SHORT_TEXT_LENGTH ];
	CHAR			GenderName;
	CHAR			GenderNameShort;
	CHAR			Region;
	CHAR			ActualRegion;
	CHAR			FirstLanguage;
	CHAR			SecondLanguage;
	CHAR			ThirdLanguage;
	CHAR			StateOfDevelopment;
	CHAR			GroupMembership;
	CHAR			GameImportance;
	CHAR			LeagueStandard;
	CHAR			LeagueSelected;
	CHAR			GamesPlayed;
	CHAR			CitizenShipYears;

	static unsigned short index;
	static std::vector<cNation> v;

	cNation() {}
	~cNation(void) { }
	void CSV(std::stringstream &, const char &);
	std::string StrSelected();

	static void ExportCSV();
	static std::string StrName(long);
};