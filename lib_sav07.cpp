#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "lib_sav07.h"


/* ======================= */
/*      CSV FUNCTIONS      */
/* ======================= */

// --- Create a new CSV for writing to --- //
bool ehm::CreateCSV(std::fstream &file, const char filename[])
{
	std::cout << "Generating " + (std::string) filename;

	// Create destination csv file
	file.open(filename, std::ios::out | std::ios::trunc);

	if(!file.is_open())
	{
		std::cout << "ERROR" << std::endl;
		return false;
	}

	return true;
}

// --- Convert a file from one delimiter type to another --- //
bool ehm::DelimiterConvert(const char filename[], const char &d_out)
{
	// Determine what to delimiter to convert from
	const char d_in = (d_out == ',') ? ';' : ',';

	// Open the file
	std::cout << filename;
	std::fstream file;		
	file.open (filename, std::ios::in | std::ios::out | std::ios::binary);
	
	if(!file.is_open())
	{
		std::cout << "ERROR: Unable to open " << filename << " for reading" << std::endl;
		return false;
	}

	// Calculate file size
	file.seekg (0, std::ios::end);
	int filesize = static_cast<int>(file.tellg());
	file.seekg (0, std::ios::beg);

	// Dynamically create an array to buffer the entire file to memory. The maximum size for a file is approx 2gb
	char *buffer = new (std::nothrow) char[filesize];
	if(buffer == 0)
	{
		std::cout << "ERROR: Unable allocate memory for the file buffer" << std::endl;
		return false;
	}

	// Read the file to the buffer
	file.read(buffer, filesize);
	file.close();

	// Boolean flag to determine whether or not any delimiter changes need to be made to the file
	bool flag_modified = false;

	// Replace the d_in delimiter with d_out
	for(int i = 0; i < filesize; ++i)
		if(buffer[i] == d_in)
		{
			buffer[i] = d_out;
			flag_modified = true;
		}

	// Write the converted buffer back to the file if any delimiters were found
	if(flag_modified == true)
	{
		file.open (filename, std::fstream::out | std::fstream::trunc | std::ios::binary);

		if(!file.is_open())
		{
			std::cout << "ERROR" << std::endl;
			return false;
		}

		file.write (buffer, filesize);
		file.close();

		std::cout << filesize << "DONE" << std::endl;
	}

	else
		std::cout << filesize << "SKIPPED" << std::endl;

	// Delete the buffer once finished
	delete [] buffer;	

	return true;
}

// --- Detect delimiter based up a string of text --- //
char ehm::DelimiterDetect(const std::string &text)
{
	unsigned short count = 0;

	for(auto itr = text.begin(); itr < text.end(); ++itr)
		if(*itr == ';')
			++count;

	// If the number of semicolons is greater than zero, return the delimiter as semicolon; otherwise return it as comma
	return (count > 0) ? ';' : ','; 
}

// --- Determine default delimiter based upon system locale --- //
char ehm::DelimiterLocale()
{
	return (std::use_facet<std::numpunct<char>>(std::cout.getloc()).decimal_point() == '.') ? ',' : ';';
}

// --- Parse a string of delimited text (array method) --- //
void ehm::Parse(std::string string_buffer[], const int &max_element, const std::string &csv_string, const char &delimiter)
{
	std::stringstream csv_line(csv_string);

	// Parse each delimiter until the final delimiter
	for(int i = 0; i < (max_element-1); ++i)
		std::getline(csv_line, string_buffer[i], delimiter);

	// After the final delimiter, get the remaining text from the line
	getline(csv_line, string_buffer[max_element-1]);

	return;
}

// --- Parse a string of delimited text (vector method) --- //
void ehm::Parse(std::vector<std::string> &string_buffer, const short &columns, const std::string &csv_string, const char &delimiter)
{
	// Clear and resize the buffer before proceeding
	string_buffer.clear();
	string_buffer.resize(columns);

	// Stringstream the string of text
	std::stringstream csv_line(csv_string);

	// Parse each delimiter until the final delimiter
	for(int i = 0; i < columns; ++i)
		std::getline(csv_line, string_buffer[i], delimiter);

	// After the final delimiter, get the remaining text from the line
	getline(csv_line, string_buffer[columns-1]);

	return;
}

// --- Read a CSV delimited file into vector of strings --- //
char ehm::ReadCSV(const char filename[], std::vector<std::vector<std::string>> &vect, const short &columns, const short &header_rows, const bool &setting)
{
	std::cout << "Loading " + (std::string) filename << "\t";

	std::fstream file (filename, std::ios::in);

	// Abort if the file could not be opened
	if(!file.is_open())
	{
		std::cout << "ERROR" << std::endl;
		return -1;
	}

	// Calculate file size
	file.seekg (0, std::ios::end);
	std::streamoff filesize = file.tellg();
	file.seekg (0, std::ios::beg);

	// Buffers
	std::string csv_string;				// Line of text from the csv file
	std::vector<std::string> buffer;	// Buffer for storing the parsed data
	buffer.reserve(columns);			// Reserve the correct number of elements in the buffer according to the number columns of data
	char flag = 0;				// Flag used to return the setting or file open success (depending on whether the setting has been requested in the function call)
	char d	= ',';						// Delimiter type. Default as comma to start with. It can be changed later using DelimiterDetect().

	if(setting == false)
	{
		// Skip the two header rows
		for(short i = 0; i < header_rows; ++i)
			std::getline(file, csv_string);

		// Detect the d based upon the header row
		d = ehm::DelimiterDetect(csv_string);
	}
	else
	{
		// Get the first header row...
		std::getline(file, csv_string);

		// Detect the d based upon the header row
		d = ehm::DelimiterDetect(csv_string);

		// ...and check the first column for the setting text
		ehm::Parse(buffer, columns, csv_string, d);

		// Check for settings that will result in a TRUE flag
		if(!buffer[0].empty() && (ehm::StripText(buffer[0], true) == "imperial"))
			flag = 1;

		// Skip and remaining header rows
		for(short i = 1; i < header_rows; ++i)
			std::getline(file, csv_string);
	}

	while(file.tellg() < filesize)
	{
		// Get the line of csv and parse it
		std::getline(file, csv_string);
		ehm::Parse(buffer, columns, csv_string, d);

		// Only add the data to the vector if both the first two columns of data are present (i.e. not empty)
		if(!buffer[0].empty() && !buffer[1].empty())
			vect.push_back(buffer);
	}

	file.close();

	std::cout << vect.size()  << "\t" << "DONE" << std::endl;

	return flag;
}

// --- Write a stringsteam to csv --- //
bool ehm::WriteCSV(const char filename[], std::stringstream &ss)
{
	std::cout << std::setiosflags(std::ios::left) << std::setw(40) << "Exporting " + (std::string) filename;

	std::fstream file (filename, std::ios::out | std::ios::trunc);

	// Abort if the file could not be created
	if(!file.is_open())
	{
		std::cout << "ERROR" << std::endl;
		return false;
	}

	file << ss.str();

	std::cout << std::setw(9) << file.tellg() << "DONE" << std::endl;

	file.close();

	return true;
}


/* ======================== */
/*      DATE FUNCTIONS      */
/* ======================== */

// --- Convert an EHM date to a standard date and return as a delimited string --- //
std::string ehm::DelimDate(SI_DATE &date)
{
	short day;
	short month;
	std::stringstream ss;
	char d = DelimiterLocale();

	StandardDate(date.day, day, month, date.leap_year);

	ss << day << d << month << d << date.year;

	return ss.str();
}

// --- Convert a standard date to an EHM date --- //
short ehm::EHMDate(short &day, short &month, const bool &leap_year)
{
	short month_lengths[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

	if(leap_year == true)
		month_lengths[1] = 29;

	short date = 0;

	// Prevent any dates out of range prior to processing.
	if(day < 1) day = 1;
	else if(day > 31) day = 31;

	if(month < 1) month = 1;
	else if(month > 12) month = 12;

	for(short i = 0; i < (month-1); ++i) date += month_lengths[i];

	// The first day of the year is zero. Therefore you must subtract one from the date.
	day += (date - 1);

	// Prevent any dates out of range after processing.
	if(day < 0) day = 0;
	else if(day > 365) day = 365;

	return day;
}

// --- Check whether a given year is a leap year --- //
bool ehm::LeapYearCheck(const short &year)
{
	return((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

// --- Convert an EHM date to a standard date. ehm_day is passed by value because temporary changes must be made to it during the calculation process --- //
void ehm::StandardDate(short ehm_day, short &day, short &month, const bool &leap_year)
{
	short month_length[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	short month_days = 0;
	month = 0;

	if(leap_year == true) month_length[1] = 29;

	// The first SI_DATE day of the year is zero. Therefore you must add one to the si_days before conversion.
	++ehm_day;

	while(ehm_day > month_days) month_days += month_length[(month)++];

	day = ehm_day - month_days + month_length[(month)-1];

	// Prevent any dates out of range (well, at least the day won't exceed 31).
	if(day < 0) day = 0;
	else if(day > 31) day = 31;

	if(month < 1) month = 1;
	else if(month > 12) month = 12;

	return;
}


/* ======================== */
/*      TEXT FUNCTIONS      */
/* ======================== */

// --- Convert SI Font text to ASCII text. The bLowerCase bool enables conversion to lower case --- //
std::string ehm::ASCII(std::string &ehm_text, const bool &lower_case)
{
	// Don't process the string if it is empty
	if(ehm_text.empty())
		return ehm_text;

	// Multidimensional array of SI font characters ([i][0]) and ASCII characters ([i][1])
	const int font[][2] =
	{		
		{ '\xBC', '\x43' },	// C - Caron - Uppercase
		{ '\xA0', '\x63' },	// c - Caron - Lowercase
		{ '\xBE', '\x44' },	// D - Caron - Uppercase
		{ '\xBB', '\x64' },	// d - Caron - Lowercase
		{ '\x86', '\x45' },	// E - Caron - Uppercase
		{ '\x90', '\x65' }, // e - Caron - Lowercase
		{ '\xB1', '\x4E' },	// N - Caron - Uppercase
		{ '\x8F', '\x6E' },	// n - Caron - Lowercase
		{ '\xB3', '\x52' },	// R - Caron - Uppercase
		{ '\xA7', '\x72' },	// r - Caron - Lowercase		
		{ '\x8A', '\x53' },	// S - Caron - Uppercase
		{ '\xBD', '\x53' },	// S - Caron - Uppercase
		{ '\x9A', '\x73' },	// s - Caron - Lowercase
		{ '\x87', '\x55' },	// U - Ring Above - Uppercase
		{ '\x9E', '\x7A' },	// z - Caron - Lowercase
		{ '\x9F', '\x7A' },	// z - Caron - Lowercase		
		{ '\x8E', '\x5A' },	// Z - Caron - Uppercase		
		{ ',', '_'},		// Comma delimiter
		{ ';', '_'}			// Semicolon delimiter
	};

	short font_size = sizeof(font)/sizeof(*font);

	// Check for SI Font characters
	for(short i = 0; i < font_size; ++i)
		replace(ehm_text.begin(), ehm_text.end(), font[i][0], font[i][1]);

	// Remove trademark symbol if present at the end of the string
	if(ehm_text[ehm_text.length()-1] == '\x99')
		ehm_text.erase(ehm_text.length()-1);

	// Convert the text to lower case
	if(lower_case == true)
		ehm::LowerCase(ehm_text);

	return ehm_text;
}

// --- Convert text to lowercase --- //
void ehm::LowerCase(std::string &text)
{
	// Multidimensional array of uppercase ([i][0]) to lowercase characters ([i][1])
	const int font[][2] =
	{
		{ '\xC0', '\xE0' },	// A - Grave - Uppercase
		{ '\xC1', '\xE1' },	// A - Acute - Uppercase
		{ '\xC2', '\xE2' },	// A - Circumflex - Uppercase
		{ '\xC3', '\xE3' },	// A - Tilde - Uppercase
		{ '\xC4', '\xE4' },	// A - Umlauts - Uppercase
		{ '\xC5', '\xE5' },	// A - Ring Above - Uppercase
		{ '\xC6', '\xE6' },	// AE - Joined - Uppercase
		{ '\xC7', '\xE7' },	// C - Cedilla - Uppercase
		{ '\xC8', '\xE8' },	// E - Grave - Uppercase
		{ '\xC9', '\xE9' },	// E - Acute - Uppercase
		{ '\xCA', '\xEA' },	// E - Circumflex - Uppercase
		{ '\xCB', '\xEB' },	// E - Umlauts - Uppercase
		{ '\xCC', '\xEC' },	// I - Grave - Uppercase
		{ '\xCD', '\xED' },	// I - Acute - Uppercase
		{ '\xCE', '\xEE' },	// I - Circumflex - Uppercase
		{ '\xCF', '\xEF' },	// I - Umlauts - Uppercase
		{ '\xD1', '\xF1' },	// N - Tilde - Uppercase
		{ '\xD2', '\xF2' },	// O - Grave - Uppercase
		{ '\xD3', '\xF3' },	// O - Acute - Uppercase
		{ '\xD4', '\xF4' },	// O - Circumflex - Uppercase
		{ '\xD5', '\xF5' },	// O - Tilde - Uppercase
		{ '\xD6', '\xF6' },	// O - Umlauts - Uppercase
		{ '\xD8', '\xF8' },	// O - Stroke - Uppercase
		{ '\xD9', '\xF9' },	// U - Grave - Uppercase
		{ '\xDA', '\xFA' },	// U - Acute - Uppercase
		{ '\xDB', '\xFB' },	// U - Circumflex - Uppercase
		{ '\xDC', '\xFC' },	// U - Umlauts - Uppercase
		{ '\xDD', '\xFD' },	// Y - Acute - Uppercase
		{ '\x9F', '\xFF' },	// Y - Umlauts - Uppercase
		{ '\xDE', '\xFE' }	// ? - Thorn - Uppercase
	};

	short font_size = sizeof(font)/sizeof(*font);

	// Convert text to lowercase
	int(*pf)(int)=tolower;
	transform(text.begin(), text.end(), text.begin(), pf);

	// Convert additional accented characters to lowercase
	for(short i = 0; i < font_size; ++i)
		replace(text.begin(), text.end(), font[i][0], font[i][1]);

	return;
}

// --- Strip ASCII text by converting carons and removing trailing 'TM' symbols. The lower_case bool enables conversion to lower case --- //
std::string ehm::StripText(std::string &text, const bool &lower_case)
{
	// Don't process the string if it is empty
	if(text.empty())
		return text;

	// Before proceeding, check for and remove any text qualifiers. Some software encloses text within speech marks or apostrophes in csv files
	if((text[0] == '\"' && text[text.length()-1] == '\"') || (text[0] == '\'' && text[text.length()-1] == '\''))
	{
		text.erase(text.begin());
		text.erase(text.length()-1);
	}

	// Multidimensional array of strip characters ([i][0]) and replace characters ([i][1])
	const int font[][2] =
	{		
		{ '\x8A', '\x53' },	// S - Caron - Uppercase
		{ '\x9A', '\x73' },	// s - Caron - Lowercase
		{ '\x8E', '\x5A' },	// Z - Caron - Uppercase
		{ '\x9E', '\x7A' }	// z - Caron - Lowercase
	};

	short font_size = sizeof(font)/sizeof(*font);

	// Check for bad characters
	for(short i = 0; i < font_size; ++i)
		replace(text.begin(), text.end(), font[i][0], font[i][1]);

	// Remove trademark symbol if present at the end of the string
	if(text[text.length()-1] == '\x99')
		text.erase(text.length()-1);

	// Convert the text to lower case
	if(lower_case == true)
		ehm::LowerCase(text);

	// If the text string consists of solely a space then erase it. Single space strings are likely to be an artefact from text qualified cells that were subsequently blanked in the spreadsheet software.
	if(text == " ")
		text.clear();

	return text;
}