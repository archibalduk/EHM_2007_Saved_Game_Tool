#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "staff_history.h"

// --- Static constructors --- //
unsigned short cStaffHistory::index;
std::vector<cStaffHistory> cStaffHistory::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export staff data to csv --- //
void cStaffHistory::CSV(std::stringstream &ss, const char &d)
{
	ss << ehm::DelimDate(DateOfGame) << d << cClub::StrClubName(Club) << std::endl;
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export staff data to csv --- //
void cStaffHistory::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << "dd" << d << "mm" << d << "yyyy" << d << "Team" << std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_staff_history.csv", ss);

	return;
}