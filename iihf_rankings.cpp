#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "iihf_rankings.h"

// --- Static constructors --- //
unsigned short cIIHFRankings::index;
std::vector<cIIHFRankings> cIIHFRankings::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Calculate IIHF total scores --- //
void cIIHFRankings::CalculateScore()
{
	ScoreTotal = static_cast<int>
	(
		(ScoreYear1 * 1.00) +
		(ScoreYear2 * 0.75) +
		(ScoreYear3 * 0.50) +
		(ScoreYear4 * 0.25)
	);

	return;
}

// --- Export IIHF ranking data to csv --- //
void cIIHFRankings::CSV(std::stringstream &ss, const char &d)
{
	ss << NationID << d << cNation::StrName(NationID) << d << Unk_01 << d << Unk_02 << d << Unk_03 << d << Unk_04 << d << Unk_05 << d << Unk_06 << d << RankYear1 << d << RankYear2 << d << ScoreYear1 << d << ScoreYear2 << d << ScoreYear3 << d << ScoreYear4 << d << ScoreYear5 << d << ScoreYear6 << d << ScoreTotal << std::endl;
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export IIHF ranking data to csv --- //
void cIIHFRankings::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss << "Nation ID" << d << "Nation" << d << "Unk_01" << d << "Unk_02" << d << "Unk_03" << d << "Unk_04" << d << "Unk_05" << d << "Unk_06" << d << "Rank Yr 1" << d << "Rank Yr 2" << d << "Score Yr 1" << d << "Score Yr 2" << d << "Score Yr 3" << d << "Score Yr 4" << d << "Score Yr 5" << d << "Score Yr 6" << d << "Total Score" << std::endl;

	// Calculate IIHF scores and export each row of IIHF ranking data to csv
	for(auto itr : v)
	{
		itr.CalculateScore();
		itr.CSV(ss, d);
	}

	ehm::WriteCSV("sav_iihf_rankings.csv", ss);

	return;
}