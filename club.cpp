#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "club.h" 

// --- Static constructors --- //
std::vector<cSavIndex> cClub::index;
std::vector<cClub> cClub::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export club data to csv --- //
void cClub::CSV(std::stringstream &ss, const char &d)
{
	ss << ID << d << ehm::ASCII((std::string)Name, false) << d << StrCompName(ID) << d << cNation::StrName(Nation) << d << Cash << d << PlayerBudget << d << static_cast<unsigned short>(MarketSize) << d << Reputation << d << static_cast<unsigned short>(LastPosition) << d << static_cast<short>(EuroFlag) << d << static_cast<short>(EuroSeeding) << d << StrCompSelected(Division) << d << cStadium::StrName(Stadium) << std::endl;
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export club data to csv --- //
void cClub::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << "Club ID" << d << "Club Name" << d << "League" << d << "Nation" << d << "Cash" << d << "Player Budget" << d << "Market Size" << d << "Reputation" << d << "Last Position" << d << "Euro Flag" << d << "Euro Seeding" << d << "League Selected" << d << "Arena" << std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_club.csv", ss);

	return;
}

// --- Return club name string --- //
std::string cClub::StrClubName(long id)
{
	if(id < 0)
		return "_ufa";

	else if(static_cast<unsigned int>(id) >= v.size())
		return "_out of range";

	return ehm::ASCII((std::string)v[id].Name, false);
}

// --- Return club's comp name string --- //
std::string cClub::StrCompName(long id)
{
	if(id < 0 || static_cast<unsigned int>(id) >= v.size())
		return "_ufa";

	return cClubComp::StrCompName(v[id].Division);
}

// --- Return league selected status string --- //
std::string cClub::StrCompSelected(long id)
{
	if(id < 0 || static_cast<unsigned int>(id) >= v.size())
		return "Out of Range";

	return cClubComp::v[id].StrSelected();
}

// --- Write the data to a single dat file --- //
void cClub::WriteData()
{
	std::fstream file("e_club.dat", std::fstream::out | std::fstream::trunc | std::ios::binary);

	for(unsigned long i = 0; i < v.size(); ++i)
		file.write((char*)&v[i], CLUB_DAT);

	file.close();

	return;
}