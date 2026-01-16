#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "fixtures.h"

// --- Static constructors --- //
std::vector<cSavIndex> cFixtures::index;
std::vector<cFixtures> cFixtures::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export fixture data to csv --- //
void cFixtures::CSV(std::stringstream &ss, const char &d)
{
	// Date buffers
	SI_DATE Game1 = { Game1_day, Game1_year, ehm::LeapYearCheck(Game1_year) };
	SI_DATE Game2 = { Game2_day, Game2_year, ehm::LeapYearCheck(Game2_year) };
	SI_DATE Game3 = { Game3_day, Game3_year, ehm::LeapYearCheck(Game3_year) };

	ss	<< cClubComp::StrCompName(Comp) << d
		<< cStadium::StrName(Stadium) << d
		<< ID << d
		<< Played << d
		<< cClub::StrClubName(ClubHome) << d
		<< cClub::StrClubName(ClubRoad) << d
		<< Unk_05 << d
		<< Unk_06 << d
		<< ehm::DelimDate(Game1) << d
		<< ehm::DelimDate(Game2) << d
		<< ehm::DelimDate(Game3) << d
		<< Unk_07 << d
		<< Unk_08 << d
		<< Unk_09 << d
		<< Unk_ID << d
		<< Unk_10 << d
		<< Unk_11 << d
		<< Unk_12 << d
		<< Unk_13 << d
		<< Unk_14 << d
		<< static_cast<short>(Unk_15) << d
		<< static_cast<short>(Score_RegularTime_Home) << d
		<< static_cast<short>(Score_RegularTime_Road) << d
		<< static_cast<short>(Score_OT_Home) << d
		<< static_cast<short>(Score_OT_Road) << d		
		<< static_cast<short>(Goals_PenaltyShots_Home) << d
		<< static_cast<short>(Goals_PenaltyShots_Home) << d
		<< static_cast<short>(Score_Aggregate_Home) << d
		<< static_cast<short>(Score_Aggregate_Road) << d
		<< static_cast<short>(Goals_Period1_Home) << d
		<< static_cast<short>(Goals_Period1_Road) << d
		<< static_cast<short>(Goals_Period2_Home) << d
		<< static_cast<short>(Goals_Period2_Road) << d
		<< static_cast<short>(Goals_Period3_Home) << d
		<< static_cast<short>(Goals_Period3_Road) << d
		<< static_cast<short>(Goals_OT_Home) << d
		<< static_cast<short>(Goals_OT_Road) << d
		<< static_cast<short>(PP_Home) << d
		<< static_cast<short>(PPG_Home) << d
		<< static_cast<short>(PP_Road) << d
		<< static_cast<short>(PPG_Road) << d
		<< static_cast<short>(SHG_Home) << d
		<< static_cast<short>(SHG_Road) << d
		<< static_cast<short>(Unk_30) << d
		<< static_cast<short>(Unk_31) << d
		<< static_cast<short>(Unk_32) << d
		<< static_cast<short>(Unk_33) << d
		<< static_cast<short>(Unk_34) << d
		<< static_cast<short>(Unk_35) << d
		<< static_cast<short>(Unk_36)
		<< std::endl;
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export fixture data to csv --- //
void cFixtures::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss	<< d << d << d << d << d << d << d << d << "|--" << d << "Game 1" << d << "--|" << d << "|--" << d << "Game 2" << d << "--|" << d << "|--" << d << "Game 3" << d << "--|" << std::endl
		<< "League" << d
		<< "Arena" << d
		<< "Fixture ID" << d
		<< "Played?" << d
		<< "Home Team" << d
		<< "Road Team" << d
		<< "Unk 05" << d
		<< "Unk 06" << d
		<< "dd" << d << "mm" << d << "yyyy" << d
		<< "dd" << d << "mm" << d << "yyyy" << d
		<< "dd" << d << "mm" << d << "yyyy" << d
		<< "Unk_07" << d
		<< "Unk_08" << d
		<< "Unk_09" << d
		<< "Another ID??" << d
		<< "Unk_10" << d
		<< "Unk_11" << d
		<< "Unk_12" << d
		<< "Unk_13" << d
		<< "Unk_14" << d
		<< "Unk_15" << d
		<< "Score (Regular Time) (Home)" << d
		<< "Score (Regular Time) (Road)" << d
		<< "Score (Overtime) (Home)" << d
		<< "Score (Overtime) (Road)" << d
		<< "Penalty Shots (Home)" << d
		<< "Penalty Shots (Home)" << d
		<< "Aggregate Score (Home)" << d
		<< "Aggregate Score (Road)" << d
		<< "Goals (P1) (Home)" << d
		<< "Goals (P1) (Road)" << d
		<< "Goals (P2) (Home)" << d
		<< "Goals (P2) (Road)" << d
		<< "Goals (P3) (Home)" << d
		<< "Goals (P3) (Road)" << d
		<< "Goals (OT) (Home)" << d
		<< "Goals (OT) (Road)" << d
		<< "PP (Home)" << d
		<< "PPG (Home)" << d
		<< "PP (Road)" << d
		<< "PPG (Road)" << d
		<< "SHG (Home)" << d
		<< "SHG (Road)" << d
		<< "Unk_30" << d
		<< "Unk_31" << d
		<< "Unk_32" << d
		<< "Unk_33" << d
		<< "Unk_34" << d
		<< "Unk_35" << d
		<< "Unk_36"
		<< std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_fixtures.csv", ss);

	return;
}
