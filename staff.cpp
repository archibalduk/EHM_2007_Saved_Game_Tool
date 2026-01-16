#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "staff.h"

// --- Static constructors --- //
unsigned short cStaff::index;
std::vector<cStaff> cStaff::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export staff data to csv --- //
void cStaff::CSV(std::stringstream &ss, const char &d)
{
	ss << ID << d << StrJobForClub() << d << DelimName() << d << ehm::DelimDate(DateOfBirth) << d << cClub::StrClubName(ClubContracted) << d << cClub::StrCompName(ClubContracted) << d << cClub::StrClubName(ClubPlaying) << d << cClub::StrCompName(ClubPlaying) << d << NonPlayerData << d << PlayerData << std::endl;
	return;
}

// --- Return staff name as delimited text --- //
std::string cStaff::DelimName()
{
	std::stringstream ss;
	ss << cNames::StrFirstName(FirstName);
	ss << ehm::DelimiterLocale();
	ss << cNames::StrSecondName(SecondName);

	return ss.str();
}

// --- Return Job For Club as a string --- //
std::string cStaff::StrJobForClub()
{
	std::string Job[] =
	{
		"Invalid",
		"Chairman",
		"Managing Director",
		"President",
		"Director of Personnel",
		"GM",
		"Assistant GM",
		"Head Coach",
		"Coach",
		"Scout",
		"Physio",
		"Player",
		"Player/Coach",
		"Media Pundit",
		"Retired",
		"Head Scout",
		"GM/Head Coach"
	};

	if(JobForClub < 0 || JobForClub > 16)
		return "_OUT OF RANGE";

	return Job[JobForClub];
}

/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export staff data to csv --- //
void cStaff::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << d << d << d << d << "|--" << d << "Date of Birth" << d << "--|" << d << "|-- Team" << d << "Contracted --|" << d << "|-- Team Playing" << d << "For --|" << std::endl
	   << "Staff ID" << d << "Staff Type" << d << "First Name" << d << "Second Name" << d << "dd" << d << "mm" << d << "yyyy" << d << "Club" << d << "League" << d << "Club" << d << "League" << d << "Non-Player ID" << d << "Player ID" << std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_staff.csv", ss);

	return;
}

// --- Find the linked Staff ID using a Player ID --- //
long cStaff::FindPlayer(const long key)
{
	/*
	for(auto itr : v)
		if(itr.PlayerData == key)
			return itr.ID;
			*/
	int min = 0;
	int max = static_cast<int>(v.size() - 1);
	int mid = (max - min) / 2;

	int i = min;
	int x = max;

	while(i <= mid && x >= mid)
	{
		if(v[i].PlayerData == key)
			return i;
		else if(v[x].PlayerData == key)
			return x;

		++i;
		--x;
	}

	return -1;
}

// --- Return delimited name string from a Staff ID (including protection from out of range values) --- //
std::string cStaff::StrDelimName(const long id)
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();
	
	if(static_cast<unsigned int>(id) < 0)
	{
		ss << "_n/a" << d << "_n/a";
		return ss.str();
	}
	else if(static_cast<unsigned int>(id) >= v.size())
	{
		ss << "_out of range" << d << "_out of range";
		return ss.str();
	}

	return v[id].DelimName();
}

// --- Return job for club from a Staff ID (including protection from out of range values) --- //
std::string cStaff::StrStaffJobForClub(const long id)
{
	if(static_cast<unsigned int>(id) < 0 || static_cast<unsigned int>(id) >= v.size())	
		return "_no staff";

	return v[id].StrJobForClub();
}