#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "nation.h"
#include "lib_sav07.h"

class cIIHFRankings
{
public:
	int NationID;
	unsigned short Unk_01;
	unsigned short Unk_02;
	unsigned short Unk_03;
	unsigned short Unk_04;
	unsigned short Unk_05;
	unsigned short Unk_06;
	short RankYear1;
	short RankYear2;
	int ScoreYear1;
	int ScoreYear2;
	int ScoreYear3;
	int ScoreYear4;
	int ScoreYear5;
	int ScoreYear6;
	int ScoreTotal;

	static unsigned short index;
	static std::vector<cIIHFRankings> v;

	cIIHFRankings() {}
	~cIIHFRankings(void) { }
	void CalculateScore();
	void CSV(std::stringstream &, const char &);

	static void ExportCSV();
};