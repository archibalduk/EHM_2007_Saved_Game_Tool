#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "nation.h"

// --- Static constructors --- //
unsigned short cNation::index;
std::vector<cNation> cNation::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export nation data to csv --- //
void cNation::CSV(std::stringstream &ss, const char &d)
{
	ss << ID << d << ehm::ASCII((std::string)Name, false) << d << static_cast<unsigned short>(LeagueSelected) << d << static_cast<unsigned short>(GamesPlayed) << d << IIHFRankingScore << d << IIHFRankingScore03 << d << IIHFRankingScore02 << d << IIHFRankingScore01 << d << IIHFRankingScore00 << d << IIHFRankingScore99 << d << IIHFRankingScore98 << std::endl;
	return;
}

// --- Return nation selected status string --- //
std::string cNation::StrSelected()
{
	std::string str_selected[] =
	{
		"N/A",
		"Selected",
		"Enhanced"
	};

	if(LeagueSelected < 0 || LeagueSelected > 2)
		return "_out of range";

	return str_selected[LeagueSelected];
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export nation data to csv --- //
void cNation::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << "Nation ID" << d << "Nation" << d << "League Selected" << d << "Games Played" << d << "IIHF Ranking Score" << d << "IIHF 03" << d << "IIHF 02" << d << "IIHF 01" << d << "IIHF 00" << d << "IIHF 99" << d << "IIHF 98" << std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_nation.csv", ss);

	return;
}

// --- Return nation name string --- //
std::string cNation::StrName(long id)
{
	if(static_cast<unsigned int>(id) < 0)
		return "_none";
	else if(static_cast<unsigned int>(id) >= v.size())
		return "_of of range";

	return ehm::ASCII((std::string)v[id].Name, false);
}