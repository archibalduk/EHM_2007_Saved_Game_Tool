#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "stadium.h"

// --- Static constructors --- //
unsigned short cStadium::index;
std::vector<cStadium> cStadium::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export stadium data to csv --- //
void cStadium::CSV(std::stringstream &ss, const char &d)
{
	ss << ID << d << ehm::ASCII((std::string)Name, false) << d << cCity::StrName(City) << std::endl;
	return;
}

/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export stadium data to csv --- //
void cStadium::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << "Arena ID" << d << "Arena" << d << "City" << std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_stadium.csv", ss);

	return;
}

// --- Return stadium name string --- //
std::string cStadium::StrName(long id)
{
	if(static_cast<unsigned int>(id) < 0)
		return "_none";
	else if(static_cast<unsigned int>(id) >= v.size())
		return "_of of range";

	return ehm::ASCII((std::string)v[id].Name, false);
}