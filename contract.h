#pragma once

#include <fstream>
#include <vector>

#include "club.h"
#include "staff.h"
#include "lib_sav07.h"

class cContract
{
public:
	int StaffID;	// 4
	int	ClubContracted;	// 8
	char Unk_1[8];	// 16
	int CapHit_wk;		// 20
	int Salary01_wk;	// 24
	int Salary02_wk;	// 28
	int Salary03_wk;	// 32
	int Salary04_wk;	// 36
	int Salary05_wk;	// 40
	int Salary06_wk;	// 44
	int Salary07_wk;	// 48
	int Salary08_wk;	// 52
	int Salary09_wk;	// 56
	int Salary10_wk;	// 60
	char BonusAchieved;	// 61
	char BonusGP_amount;	// 62
	int BonusGP_value;	// 66
	char BonusGoals_amount;	// 67
	int BonusGoals_value;	// 71
	char BonusAssists_amount;	// 72
	int BonusAssists_value;	// 76
	char BonusPoints_amount;	// 77
	int BonusPoints_value;	// 81
	char BonusPPG_amount;	// 82
	int BonusPPG_value;	// 86
	char BonusSHG_amount;	// 87
	int BonusSHG_value;	// 91
	char BonusWins_amount;	// 92
	int BonusWins_value;	// 96
	char BonusShutouts_amount;	// 97
	int BonusShutouts_value;	// 101
	char BonusGAA_amount;	// 102
	int BonusGAA_value;	// 106
	char BonusSaves_amount;	// 107
	int BonusSaves_value;		// 111
	char BonusPlusMinus_amount;	// 112
	int BonusPlusMinus_value;	// 116
	char Unk_2[49];	// +44	//160
	bool Clause_NHLRelease;	// 161
	char Clause_PlayerOptionYear;	// Might be bools	// 162
	char Clause_NoTrade;	// 163
	char Clause_TwoWay;	// 164
	char Clause_Relegation;	// 165
	char Clause_ProfessionalOffer;	// 166
	char Salary_TwoWay;	// Percentage	// 167
	SI_DATE ContractStart;	// Might be Date Joined rather than Started	// 172
	SI_DATE ContractExpiry;	// 177
	char ContractType;	// 178
	char Unk_3[13];	// +13	// 191
	char Unk_4[13]; // Probably the future settings	209

	int CapHit_yr;
	int Salary01_yr;
	int Salary02_yr;
	int Salary03_yr;
	int Salary04_yr;
	int Salary05_yr;
	int Salary06_yr;
	int Salary07_yr;
	int Salary08_yr;
	int Salary09_yr;
	int Salary10_yr;

	static unsigned short index;
	static std::vector<cContract> v;

	cContract() {}
	~cContract(void) { }
	void Salaries_Yr();
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
	static int Round(int, int);
};