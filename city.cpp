#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "city.h"

// --- Static constructors --- //
unsigned short cCity::index;
std::vector<cCity> cCity::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export city data to csv --- //
void cCity::CSV(std::stringstream &ss, const char &d)
{
	ss << ID << d << ehm::ASCII((std::string)Name, false) << d << State << d << cNation::StrName(Nation) << std::endl;
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export city data to csv --- //
void cCity::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << "City ID" << d << "City" << d << "State" << d << "Nation" << std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_city.csv", ss);

	return;
}

// --- Return city name string --- //
std::string cCity::StrName(long id)
{
	if(static_cast<unsigned int>(id) < 0)
		return "_none";
	else if(static_cast<unsigned int>(id) >= v.size())
		return "_of of range";

	return ehm::ASCII((std::string)v[id].Name, false);
}