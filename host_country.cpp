#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "host_country.h"

// --- Static constructors --- //
unsigned short cHostCountry::index;
std::vector<cHostCountry> cHostCountry::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export staff data to csv --- //
void cHostCountry::CSV(std::stringstream &ss, const char &d)
{
	ss << cClubComp::StrCompName(Comp) << d << Year << d << cNation::StrName(Host_1) << d << cNation::StrName(Host_2) << std::endl;
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export staff data to csv --- //
void cHostCountry::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << "Competition" << d << "Year" << d << "Host 1" << d << "Host 2" << std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_host_country.csv", ss);

	return;
}