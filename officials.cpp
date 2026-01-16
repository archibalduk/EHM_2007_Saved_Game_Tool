#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "officials.h"

// --- Static constructors --- //
unsigned short cOfficials::index;
std::vector<cOfficials> cOfficials::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export official data to csv --- //
void cOfficials::CSV(std::stringstream &ss, const char &d)
{
	ss << ID << d << cNames::StrFirstName(FirstName) << d << cNames::StrSecondName(SecondName) << d << ehm::DelimDate(DateOfBirth) << d << cNation::StrName(Nation) << d << cClubComp::StrCompName(ClubCompetition) << d << CurrentAbility << d << PotentialAbility << std::endl;
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export official data to csv --- //
void cOfficials::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss	<< "Official ID" << d << "First Name" << d << "Second Name" << d << "dd" << d << "mm" << d << "yyyy" << d << "Nation" << d << "Competition" << d << "Current Ability" << d << "Potential Ability" << std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_officials.csv", ss);

	return;
}