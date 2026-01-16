#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "staff.h"
#include "lib_sav07.h"

class cPlayer
{
public:
	LONG	ID;
	SHORT	CurrentAbility;	// DB
	SHORT	PotentialAbility;	// DB
	SHORT	HomeReputation;	// DB * 5
	SHORT	CurrentReputation;	// DB * 5
	SHORT	WorldReputation;	// DB * 5
	CHAR	SquadNumber;
	CHAR	InternationalSquadNumber;
	CHAR	Acceleration;	
	CHAR	Aggression;	
	CHAR	Agility;
	CHAR	Anticipation;	
	CHAR	Balance;
	CHAR	Bravery;
	CHAR	Consistency;
	CHAR	Decisions;
	CHAR	Dirtiness;
	CHAR	Flair;
	CHAR	ImportantMatches;
	CHAR	InjuryProneness;
	CHAR	Leadership;
	CHAR	Movement;
	CHAR	NaturalFitness;
	CHAR	OneOnOnes;
	CHAR	Pace;
	CHAR	Passing;
	CHAR	Positioning;
	CHAR	Reflexes;
	CHAR	Stamina;
	CHAR	Strength;
	CHAR	Teamwork;
	CHAR	Versatility;
	CHAR	Vision;
	CHAR	WorkRate;
	CHAR	Handedness;
	UCHAR	Height;
	UCHAR	Weight;
	UCHAR	FavouriteNumber;
	CHAR	Goaltender;	// DB
	CHAR	LeftDefense;	// DB
	CHAR	RightDefense;	// DB
	CHAR	LeftWing;	// DB
	CHAR	Center;	// DB
	CHAR	RightWing;	// DB
	CHAR	Agitation;
	CHAR	Blocker;
	CHAR	Checking;
	CHAR	DefensiveRole;
	CHAR	Deflections;
	CHAR	Deking;
	CHAR	Faceoffs;
	CHAR	Fighting;
	CHAR	Glove;
	CHAR	Hitting;
	CHAR	OffensiveRole;
	CHAR	PassTendency;
	CHAR	Pokecheck;
	CHAR	Rebounds;
	CHAR	Recovery;
	CHAR	Slapshot;
	CHAR	Stickhandling;
	CHAR	Wristshot;
	CHAR	Morale;
	CHAR	GoalieStyle;
	CHAR	JuniorPreference;

	static unsigned short index;
	static std::vector<cPlayer> v;

	cPlayer() {}
	~cPlayer(void) { }
	void CSV(std::stringstream &, const char &);
	void TestChanges() { Balance = 1; Acceleration = 1; Pace = 1; }

	static void ExportCSV();
};