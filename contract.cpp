#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "contract.h"

// --- Static constructors --- //
unsigned short cContract::index;
std::vector<cContract> cContract::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// ---- Convert from weekly salaries to yearly salaries --- //
void cContract::Salaries_Yr()
{
	CapHit_yr = Round(CapHit_wk, 52);
	Salary01_yr = Round(Salary01_wk, 52);
	Salary02_yr = Round(Salary02_wk, 52);
	Salary03_yr = Round(Salary03_wk, 52);
	Salary04_yr = Round(Salary04_wk, 52);
	Salary05_yr = Round(Salary05_wk, 52);
	Salary06_yr = Round(Salary06_wk, 52);
	Salary07_yr = Round(Salary07_wk, 52);
	Salary08_yr = Round(Salary08_wk, 52);
	Salary09_yr = Round(Salary09_wk, 52);
	Salary10_yr = Round(Salary10_wk, 52);

	return;
}

// --- Export contract data to csv --- //
void cContract::CSV(std::stringstream &ss, const char &d)
{
	//long StaffID = cStaff::FindPlayer(PlayerID);

	ss << StaffID << d << cStaff::StrStaffJobForClub(StaffID) << d << cStaff::StrDelimName(StaffID) << d << cClub::StrClubName(ClubContracted) << d << ehm::DelimDate(ContractStart) << d << ehm::DelimDate(ContractExpiry) << d << CapHit_yr << d << Salary01_yr << d << Salary02_yr << d << Salary03_yr << d << Salary04_yr << d << Salary05_yr << d << Salary06_yr << d << Salary07_yr << d << Salary08_yr << d << Salary09_yr << d << Salary10_yr << std::endl;
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export contract data to csv --- //
void cContract::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << d << d << d << d << "|--" << d << "Contract Start" << d << "--|" << d << "|--" << d << "Contract Expiry" << d << "--|" << std::endl
	   << "Staff ID" << d << "Staff Type" << d << "First Name" << d << "Second Name" << d << "Club" << d << "dd" << d << "mm" << d << "yyyy" << d << "dd" << d << "mm" << d << "yyyy" << d << "Cap Hit" << d << "Salary (Yr 1)" << d << "Salary (Yr 2)" << d << "Salary (Yr 3)" << d << "Salary (Yr 4)" << d << "Salary (Yr 5)" << d << "Salary (Yr 6)" << d << "Salary (Yr 7)" << d << "Salary (Yr 8)" << d << "Salary (Yr 9)" << d << "Salary (Yr 10)" << std::endl;

	// Convert weekly salaries to annual salaries and export each row of contract data to csv
	for(auto itr : v)
	{
		itr.Salaries_Yr();
		itr.CSV(ss, d);
	}

	ehm::WriteCSV("sav_contract.csv", ss);

	return;
}

// --- Round a number according to how EHM rounds yearly salaries in game --- //
int cContract::Round(int val, int multiplier)
{
	val *= multiplier;
	
	if(val < 1000)
		return (val + 5) / 10 * 10;

	else if(val < 10000)
		return (val + 50) / 100 * 100;

	else if(val < 1000000)
		return (val + 500) / 1000 * 1000;

	else
		return (val + 5000) / 10000 * 10000;
}