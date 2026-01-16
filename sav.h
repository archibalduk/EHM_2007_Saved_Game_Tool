#pragma once

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "lib_sav07.h"
#include "city.h"
#include "club.h"
#include "club_comp.h"
#include "contract.h"
#include "fixtures.h"
#include "host_country.h"
#include "iihf_rankings.h"
#include "names.h"
#include "nation.h"
#include "officials.h"
#include "player.h"
#include "stadium.h"
#include "staff.h"
#include "staff_history.h"

class cSav
{
public:
	unsigned int pos_start_;
	unsigned int length_;
	char name_[ SAV_INDEX_LETTER_LENGTH ];
	unsigned int pos_end_;
	std::string name_str_;
	std::vector<unsigned char> raw_data_;

	static unsigned int index_count_;
	static char index_header_[8];
	static unsigned int sav_pos_start_;

	cSav(const unsigned int &, const unsigned int &, const char [], std::fstream &, unsigned short);
	cSav(const std::string &, unsigned int &, const unsigned int &);
	~cSav(void) { }
	void Reposition();

	bool Extract();
	void Write(std::fstream &);
	void PrintInfo() { std::cout << std::setiosflags(std::ios::left) << std::setw(40) << name_ << raw_data_.size() << " bytes" << std::endl; }

	static bool MergeSav(const std::string &, std::vector<cSav> &);
	static bool IndexExport(std::vector<cSav> &);
	template <typename T> static void ReadData(std::vector<T> &, int, int, std::fstream &, unsigned int &, unsigned int &, unsigned short &);
	template <typename T> static void ReadData(std::vector<T> &, std::vector<cSavIndex> &, int, int, std::fstream &, unsigned int &, unsigned int &, unsigned short &, std::string &);
	template <typename T> static void WriteData(std::vector<T> &, std::vector<cSav> &, unsigned short &);
	static bool ReadSav(const std::string &, std::vector<cSav> &);
	static bool WriteSav(const std::string &, std::vector<cSav> &);
};

template void cSav::WriteData(std::vector<cPlayer> &, std::vector<cSav> &, unsigned short &);
template void cSav::WriteData(std::vector<cStaff> &, std::vector<cSav> &, unsigned short &);