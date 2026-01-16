#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "player.h"

// --- Static constructors --- //
unsigned short cPlayer::index;
std::vector<cPlayer> cPlayer::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Export player data to csv --- //
void cPlayer::CSV(std::stringstream &ss, const char &d)
{
	long StaffID = cStaff::FindPlayer(ID);
	auto s = cStaff::v[StaffID];

	ss << ID << d << StaffID << d << cStaff::StrDelimName(StaffID) << d
	   << ehm::DelimDate(s.DateOfBirth) << d
	   << cClub::StrClubName(s.ClubContracted) << d << cClub::StrCompName(s.ClubContracted) << d
	   << cClub::StrClubName(s.ClubPlaying) << d << cClub::StrCompName(s.ClubPlaying) << d
	   << CurrentAbility << d << PotentialAbility << d
	   << HomeReputation << d << CurrentReputation << d << WorldReputation << d
	   << static_cast<short>(Goaltender) << d << static_cast<short>(LeftDefense) << d << static_cast<short>(RightDefense) << d << static_cast<short>(LeftWing) << d << static_cast<short>(Center) << d << static_cast<short>(RightWing) << d
	   << static_cast<short>(DefensiveRole) << d << static_cast<short>(OffensiveRole) << d << static_cast<short>(GoalieStyle) << d
	   << static_cast<short>(Handedness) << d << static_cast<short>(FavouriteNumber) << d << static_cast<short>(SquadNumber) << d << static_cast<short>(InternationalSquadNumber) << d
	   << static_cast<short>(Height) << d << static_cast<short>(Weight) << d << static_cast<short>(JuniorPreference) << d << static_cast<short>(Aggression) << d
	   << static_cast<short>(Anticipation) << d << static_cast<short>(Bravery) << d << static_cast<short>(Consistency) << d << static_cast<short>(Decisions) << d
	   << static_cast<short>(Dirtiness) << d << static_cast<short>(Flair) << d << static_cast<short>(ImportantMatches) << d << static_cast<short>(Leadership) << d
	   << static_cast<short>(Morale) << d << static_cast<short>(PassTendency) << d << static_cast<short>(Teamwork) << d << static_cast<short>(Vision) << d
	   << static_cast<short>(WorkRate) << d << static_cast<short>(Acceleration) << d << static_cast<short>(Agility) << d << static_cast<short>(Balance) << d
	   << static_cast<short>(Fighting) << d << static_cast<short>(Hitting) << d << static_cast<short>(InjuryProneness) << d << static_cast<short>(NaturalFitness) << d
	   << static_cast<short>(Pace) << d << static_cast<short>(Stamina) << d << static_cast<short>(Strength) << d << static_cast<short>(Agitation) << d
	   << static_cast<short>(Checking) << d << static_cast<short>(Deflections) << d << static_cast<short>(Deking) << d << static_cast<short>(Faceoffs) << d
	   << static_cast<short>(Movement) << d << static_cast<short>(OneOnOnes) << d << static_cast<short>(Passing) << d << static_cast<short>(Pokecheck) << d
	   << static_cast<short>(Positioning) << d << static_cast<short>(Slapshot) << d << static_cast<short>(Stickhandling) << d << static_cast<short>(Versatility) << d
	   << static_cast<short>(Wristshot) << d << static_cast<short>(Blocker) << d << static_cast<short>(Glove) << d << static_cast<short>(Rebounds) << d
	   << static_cast<short>(Recovery) << d << static_cast<short>(Reflexes) << std::endl;
	
	return;
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export player data to csv --- //
void cPlayer::ExportCSV()
{
	std::stringstream ss;
	char d = ehm::DelimiterLocale();

	ss	<< d << d << d << d
		<< "|-- DATE" << d << "OF" << d  << "BIRTH --|" << d
		<< "¦-- CONTR" << d << "ACTED --¦" << d << "¦-- PLAYING" << d << "FOR --¦" << d
		<< "|-- ABIL" << d << "ITY --|" << d << "|--" << d
		<< "REPUTATION" << d << "--|" << d << "|--" << d << "---" << d
		<< "PLAYING" << d << "POSITIONS" << d << "---" << d << "--|" << d
		<< "|-- RO" << d << "LE --|" << d << d << d
		<< "|--" << d << "NUMBER" << d << "--|" << d << d
		<< d << d << "|--" << d << "---" << d
		<< "---" << d << "---" << d << "M" << d << "E" << d
		<< "N" << d << "T" << d << "A" << d << "L" << d
		<< "---" << d << "---" << d << "---" << d << "--|" << d
		<< "|--" << d << "P" << d << "H" << d << "Y" << d
		<< "S" << d << "I" << d << "C" << d << "A" << d
		<< "L" << d << "--|" << d << "|--" << d << "---" << d
		<< "T" << d << "E" << d << "C" << d << "H" << d
		<< "N" << d << "I" << d << "C" << d << "A" << d
		<< "L" << d << "---" << d << "---" << d << "--|" << d
		<< "|--" << d << "---" << d << "GOALTENDING" << d << "---" << d
		<< "--|" << d << "|--" << d << "---" << d << "---" << d
		<< "STAFF" << d << "ATTRIBUTES" << d << "---" << d << "---" << d
		<< "--|"
		<< std::endl
		<< "Player ID" << d << "Staff ID" << d << "First Name" << d << "Surname" << d
		<< "dd" << d << "mm" << d << "yyyy" << d
		<< "Club" << d << "League" << d << "Club" << d << "League" << d
		<< "Current" << d << "Potential" << d
		<< "Home" << d << "Current" << d << "World" << d << "G" << d
		<< "LD" << d << "RD" << d << "LW" << d << "C" << d
		<< "RW" << d << "Def" << d << "Off" << d << "Goalie Style" << d
		<< "Shoots/Catches" << d << "Favourite" << d << "Squad" << d << "International" << d
		<< "Height" << d << "Weight" << d << "Jnr Pref" << d << "Aggression" << d
		<< "Anticipation" << d << "Bravery" << d << "Consistency" << d << "Decisions" << d
		<< "Dirtiness" << d << "Flair" << d << "Important Matches" << d << "Leadership" << d
		<< "Morale" << d << "Pass Tendency" << d << "Teamwork" << d << "Vision" << d
		<< "Workrate" << d << "Acceleration" << d << "Agility" << d << "Balance" << d
		<< "Fighting" << d << "Hitting" << d << "Injuy Proneness" << d << "Natural Fitness" << d
		<< "Pace" << d << "Stamina" << d << "Strength" << d << "Agitation" << d
		<< "Checking" << d << "Deflections" << d << "Deking" << d << "Faceoffs" << d
		<< "Movement" << d << "One-on-Ones" << d << "Passing" << d << "Pokecheck" << d
		<< "Positioning" << d << "Slapshot" << d << "Stickhandling" << d << "Versatility" << d
		<< "Wristshot" << d << "Blocker" << d << "Glove" << d << "Rebounds" << d
		<< "Recovery" << d << "Reflexes" << d << "Adaptability" << d << "Amibition" << d
		<< "Determination" << d << "Loyalty" << d << "Pressure" << d << "Professionalism" << d
		<< "Sportsmanship" << d << "Temperament"
		<< std::endl;

	for(auto itr : v)
		itr.CSV(ss, d);

	ehm::WriteCSV("sav_player.csv", ss);

	return;
}