#pragma once

#include <fstream>
#include <vector>

#include "club_comp.h"
#include "nation.h"
#include "stadium.h"
#include "lib_sav07.h"

class cClub
{
public:
	LONG			ID;
	LONG			Cash;
	LONG			Attendance;
	LONG			MinAttendance;
	LONG			MaxAttendance;
	LONG			EuroFlag;
	LONG			TacticTraining[ MAX_TACTIC_TRAINING ];
	LONG			TacticSelected;
	LONG			FanSupport;
	LONG			PlayerBudget;
	NATIONS_PTR		Nation;
	CLUB_COMPS_PTR	Division;
	CLUB_COMPS_PTR	LastDivision;
	CLUB_COMPS_PTR	ReserveDivision;
	ARENAS_PTR		Stadium;
	ARENAS_PTR		PracticeFacilities;
	COLOURS_PTR		ForegroundColour1;
	COLOURS_PTR		BackgroundColour1;
	COLOURS_PTR		TrimColour1;
	COLOURS_PTR		ForegroundColour2;
	COLOURS_PTR		BackgroundColour2;
	COLOURS_PTR		TrimColour2;
	COLOURS_PTR		ForegroundColour3;
	COLOURS_PTR		BackgroundColour3;
	COLOURS_PTR		TrimColour3;
	STAFF_PTR		FavouriteStaff1;
	STAFF_PTR		FavouriteStaff2;
	STAFF_PTR		FavouriteStaff3;
	STAFF_PTR		DislikedStaff1;
	STAFF_PTR		DislikedStaff2;
	STAFF_PTR		DislikedStaff3;
	CLUBS_PTR		Rivals1;
	CLUBS_PTR		Rivals2;
	CLUBS_PTR		Rivals3;
	STAFF_PTR		Chairman;
	STAFF_PTR		DirectorList[ DIRECTOR_SIZE ];
	STAFF_PTR		Manager;
	STAFF_PTR		AssistantManager;
	STAFF_PTR		HeadCoach;
	STAFF_PTR		HeadScout;
	STAFF_PTR		SquadList[ SQUAD_SIZE ];
	STAFF_PTR		CoachList[ COACH_SIZE ];
	STAFF_PTR		ScoutList[ SCOUT_SIZE ];
	STAFF_PTR		PhysioList[ PHYSIO_SIZE ];
	STAFF_PTR		Captain;
	STAFF_PTR		AssistantCaptain1;
	STAFF_PTR		AssistantCaptain2;
	SHORT			Reputation;
	SHORT			YearFounded;
	CHAR			Name[STANDARD_TEXT_LENGTH];
	CHAR			NameShort[SHORT_TEXT_LENGTH];
	CHAR			Abbreviation[ REAL_SHORT_TEXT_LENGTH ];
	CHAR			NickName[ STANDARD_TEXT_LENGTH ];
	CHAR			GenderNameShort;
	CHAR			LastPosition;
	CHAR			ProfessionalStatus;
	CHAR			OwnStadium;
	CHAR			HomeMatchDay;
	CHAR			Training;
	CHAR			PLC;
	CHAR			GenderName;
	CHAR			EuroSeeding;
	CHAR			HasLinkedClub;
	CHAR			MarketSize;

	static std::vector<cSavIndex> index;
	static std::vector<cClub> v;

	cClub() {}
	~cClub(void) { }
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
	static std::string StrCompName(long);
	static std::string StrClubName(long);
	static std::string StrCompSelected(long);
	static void WriteData();
};