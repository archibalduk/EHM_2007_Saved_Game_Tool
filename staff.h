#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "club.h"
#include "names.h"
#include "lib_sav07.h"

class cStaff
{
public:
	LONG					ID;
	LONG					EstimatedWage;
	LONG					EstimatedValue;
	NATIONS_PTR				Nation;
	NATIONS_PTR				SecondNation;
	PLAYERS_PTR				PlayerData;
	STAFF_PREFERENCES_PTR	Preferences;
	NON_PLAYERS_PTR			NonPlayerData;
	CLUBS_PTR				NationContracted;
	CLUBS_PTR				ClubContracted;
	CLUBS_PTR				ClubPlaying;
	LONG					PlayerRightsIndex;
	CITIES_PTR				BirthTown;
	CHAR_PTR				FirstName;
	CHAR_PTR				SecondName;
	SI_DATE	 				DateOfBirth;
	SI_DATE	 				DateJoinedNation;
	SI_DATE	 				ContractExpiresNation;
	SI_DATE	 				DateJoinedClub;
	SI_DATE	 				ContractExpiresClub;
	SI_DATE 				FirstProContract;
	SHORT	 				YearOfBirth;
	UCHAR	 				InternationalApps;
	UCHAR	 				InternationalGoals;
	UCHAR	 				InternationalAssists;
	CHAR	 				JobForNation;
	CHAR	 				Adaptability;
	CHAR	 				JobForClub;
	CHAR	 				Ambition;
	CHAR	 				Determination;
	CHAR	 				Loyalty;
	CHAR	 				Pressure;
	CHAR	 				Professionalism;
	CHAR	 				Sportsmanship;
	CHAR	 				Temperament;
	CHAR	 				PlayingSquad;
	CHAR	 				Classification;
	CHAR	 				ClubValuation;
	CHAR	 				DeclaredNation;
	CHAR 					StanleyCupsWon;
	CHAR	 				SquadSelectedFor;
	CHAR	 				NationalTeamJobLevel;
	LONG	 				EstimatedWageWeekly;

	static unsigned short index;
	static std::vector<cStaff> v;

	cStaff() {}
	~cStaff(void) { }
	void CSV(std::stringstream &, const char &);
	std::string DelimName();
	std::string StrJobForClub();

	static void ExportCSV();
	static long FindPlayer(const long);
	static std::string StrDelimName(const long);
	static std::string StrStaffJobForClub(const long);
};