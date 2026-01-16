#pragma once

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <fstream>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

#include "database_flags.h"

// player_stats_man.dat = 65 bytes per record?
// STAFF_COMP_HISTORY = 58,
// PLAYER_STATS_HIST_TMP = 83
// NHL__0.tmp = First 84 bytes = Filename(NHL__0.tmp) -> 2x ints detailing the number of teams in the league -> 30x records of 137 bytes (first 4 bytes = TeamID) -> Rest of file

enum SZ_DAT
{
	CITY_DAT = 81,
	CLUB_DAT = 733,
	CLUB_COMP_DAT = 219,
	CONTRACT_DAT = 209,		// First 8 bytes = 0s -> Next 4 bytes = record count -> Current contract records (209 bytes per record) -> 8 bytes = 0s -> Next 2 bytes = record count -> Future transfer contract records (237 bytes per records) (if record count is greater than zero) -> Final 2 bytes = 0s
	IIHF_RANKINGS_DAT = 44,		// Garbage 452 bytes at end of file. Final 6 bytes of the garbage = a char followed by an SI_DATE
	NAMES_DAT = 60,
	NATION_DAT = 255,
	OFFICIALS_DAT = 44,
	PLAYER_DAT = 73,
	STADIUM_DAT = 78,
	STAFF_DAT = 116	
};

enum SZ_TMP
{
	FIXTURES_TMP = 76,
	HOST_COUNTRY_TMP = 34,	// First 2 bytes = record count
	STAFF_HISTORY_TMP = 52	// Old notes (wrongly?) stated that the size is 37 bytes
};

typedef bool	CBOOL;
typedef char	CHAR;
typedef unsigned char	UCHAR;
typedef short	SHORT;
typedef unsigned short	USHORT;
typedef double	DOUBLE;
typedef long	LONG;
typedef unsigned long	ULONG;

typedef LONG CONTINENTS_PTR;
typedef LONG NATIONS_PTR;
typedef LONG CITIES_PTR;
typedef LONG ARENAS_PTR;
typedef LONG CLUBS_PTR;
typedef LONG STAFF_PTR;
typedef LONG NON_PLAYERS_PTR;
typedef LONG PLAYERS_PTR;
typedef LONG STAFF_PREFERENCES_PTR;
typedef LONG STAFF_HISTORIES_PTR;
typedef LONG STAFF_LANGUAGES_PTR;
typedef LONG CLUB_COMPS_PTR;
typedef LONG CLUB_COMP_HISTORIES_PTR;
typedef LONG STAFF_COMPS_PTR;
typedef LONG STAFF_COMP_HISTORIES_PTR;
typedef LONG OFFICIALS_PTR;
typedef LONG COLOURS_PTR;
typedef LONG AFFILIATIONS_PTR;
typedef LONG RETIRED_NUMBERS_PTR;
typedef LONG STATES_PROVINCES_PTR;
typedef LONG CHAR_PTR;
typedef LONG DRAFTED_PLAYERS_PTR;
typedef LONG PLAYER_RIGHTS_PTR;
typedef LONG DRAFTS_PTR;

struct SI_DATE
{
	SHORT day;
	SHORT year;
	CBOOL leap_year;
};

class cSavIndex
{
public:
	std::string filename_;
	unsigned int start_pos_;
	unsigned int end_pos_;
	unsigned short index_;

	cSavIndex(std::string &filename, unsigned int &start_pos, unsigned int &end_pos, unsigned short &index) : filename_(filename), start_pos_(start_pos), end_pos_(end_pos), index_(index) {};
	~cSavIndex() {};

	unsigned int End() { return end_pos_; }
	unsigned int Start() { return start_pos_; }
};

namespace ehm
{
	// CSV Functions
	bool CreateCSV(std::fstream &, const char []);
	bool DelimiterConvert(const char [], const char &);
	char DelimiterDetect(const std::string &);
	char DelimiterLocale();
	void Parse(std::string[], const int &, const std::string &, const char &);
	void Parse(std::vector<std::string> &, const short &, const std::string &, const char &);
	char ReadCSV(const char [], std::vector<std::vector<std::string>> &, const short &, const short &, const bool & = false);
	bool WriteCSV(const char [], std::stringstream &);

	// Date Functions
	std::string DelimDate(SI_DATE &);
	short EHMDate(short &, short &, const bool &);
	bool LeapYearCheck(const short &);
	void StandardDate(short, short &, short &, const bool &);

	// Text Functions
	std::string ASCII(std::string &, const bool & = true);
	void LowerCase(std::string &);
	std::string StripText(std::string &, const bool & = true);
}

// Saved file index sizes
enum ENUM_SAV_SIZES
{
	SAV_INDEX_SZ = 268,
	INDEX_IGNORE_DATA = 8
};

// Text lengths
enum ENUM_TEXT_LENGTHS
{ 
	SAV_INDEX_LETTER_LENGTH = 260,
	LONG_TEXT_LENGTH = 101,
	STANDARD_TEXT_LENGTH = 51,
	SHORT_TEXT_LENGTH = 26,
	REAL_SHORT_TEXT_LENGTH = 6,
	THREE_LETTER_TEXT_LENGTH = 4,
	SIX_LETTER_TEXT_LENGTH = 7
};

// club staff table sizes
enum ENUM_STAFF_TABLE_SIZES
{ 
	DIRECTOR_SIZE = 3,
	SQUAD_SIZE = 75,
	SCOUT_SIZE = 15,
	COACH_SIZE = 5,
	PHYSIO_SIZE = 3
};

// Maximum number of tactics in training at once
enum ENUM_MAX_TACTIC_TRAINING
{
	MAX_TACTIC_TRAINING = 4
};

// Maximum size of a squad for a match 
enum ENUM_MAX_SQUAD_SIZE
{
	TEAM_SZ = 23
};