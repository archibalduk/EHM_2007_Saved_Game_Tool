#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "club_comp.h"

// --- Static constructors --- //
std::vector<cSavIndex> cClubComp::index;
std::vector<cClubComp> cClubComp::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export club competition data to csv --- //
void cClubComp::CSV(std::stringstream &ss, const char &d)
{
	ss << ID << d << ehm::ASCII((std::string)Name, false) << d << cNation::StrName(Nation) << d << Reputation << d << static_cast<short>(Scope) << d << StrSelected() << std::endl;
	return;
}

// --- Return league selected status string --- //
std::string cClubComp::StrSelected()
{
	std::string str_selected[] =
	{
		"N/A",
		"Selected",
		"Enhanced"
	};

	if(Selected < 0 || Selected > 2)
		return "_out of range";

	return str_selected[Selected];
}

/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export club competition data to csv --- //
void cClubComp::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << "Comp ID" << d << "League Name" << d << "Nation" << d << "Reputation" << d << "Scope" << d << "Selected" << std::endl;

	/*for(unsigned int i = pos_club_comp_; i < pos_nat_comp_; ++i)
		v[i].CSV(ss, d);*/

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_club_comp.csv", ss);

	return;
}

// --- Return comp name string --- //
std::string cClubComp::StrCompName(long id)
{
	if(id < 0)
		return "_none";

	else if(static_cast<unsigned int>(id) >= cClubComp::v.size())
		return "_out of range";

	return ehm::ASCII((std::string)v[id].Name, false);
}

// --- Write the data to a single dat file --- //
void cClubComp::WriteData()
{
	std::fstream file("e_club_comp.dat", std::fstream::out | std::fstream::trunc | std::ios::binary);

	for(unsigned long i = 0; i < v.size(); ++i)
		file.write((char*)&v[i], CLUB_COMP_DAT);

	file.close();

	return;
}