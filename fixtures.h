#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "club.h"
#include "club_comp.h"
#include "stadium.h"
#include "lib_sav07.h"

class cFixtures
{
public:
	short Comp;
	short Stadium;
	short ID;
	short Played;	// Might be two chars (the second char being the played field)
	short ClubHome;
	short ClubRoad;
	short Unk_05;
	short Unk_06;
	short Game1_year;
	short Game1_day;
	short Game2_year;
	short Game2_day;
	short Game3_year;
	short Game3_day;	
	short Unk_07;
	short Unk_08;
	short Unk_09;	
	short Unk_ID;
	short Unk_10;
	short Unk_11;
	short Unk_12;
	short Unk_13;
	short Unk_14;
	char Unk_15;
	char Score_RegularTime_Home;
	char Score_RegularTime_Road;
	char Score_OT_Home;
	char Score_OT_Road;
	char Goals_PenaltyShots_Home;
	char Goals_PenaltyShots_Road;
	char Score_Aggregate_Home;
	char Score_Aggregate_Road;
	char Goals_Period1_Home;
	char Goals_Period1_Road;
	char Goals_Period2_Home;
	char Goals_Period2_Road;
	char Goals_Period3_Home;
	char Goals_Period3_Road;
	char Goals_OT_Home;
	char Goals_OT_Road;
	char PP_Home;
	char PPG_Home;
	char PP_Road;
	char PPG_Road;
	char SHG_Home;
	char SHG_Road;
	char Unk_30;
	char Unk_31;
	char Unk_32;
	char Unk_33;
	char Unk_34;
	char Unk_35;
	char Unk_36;

	static std::vector<cSavIndex> index;
	static std::vector<cFixtures> v;

	cFixtures() {}
	~cFixtures(void) { }
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
};

// fixtures_xxx.dat = first 4 bytes record count and then 76 bytes per record
/*
// 8 bytes UNKNOWN
short Home Team
short Road Team
//short UNKNOWN
short Game 1 year
short Game 1 day
short Game 2 year
short Game 2 day
short Game 3 year
short Game 3 day
// 6 bytes UNKNOWN
// int regular season game ID (carries on from one game to another)

0A 64 = Team Austria

01 56 = MsHK Zilina
01 57 = HK Nitra
01 5A = Buffalo Sabres
01 5D = Chicago Blackhawks
01 74 = Washington Capitals

*/