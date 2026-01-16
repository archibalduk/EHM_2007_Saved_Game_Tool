#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "names.h"

// --- Static constructors --- //
std::vector<cSavIndex> cNames::index;
std::vector<cNames> cNames::v;


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Return first name string --- //
std::string cNames::StrFirstName(long id)
{
	id += index[0].Start();

	if(static_cast<unsigned int>(id) < index[0].Start() || static_cast<unsigned int>(id) > index[0].End())
		return "Out of range";

	return ehm::ASCII((std::string)v[id].Name, false);
}

// --- Return second name string --- //
std::string cNames::StrSecondName(long id)
{
	id += index[1].Start();

	if(static_cast<unsigned int>(id) < index[1].Start() || static_cast<unsigned int>(id) > index[1].End())
		return "Out of range";

	return ehm::ASCII((std::string)v[id].Name, false);
}