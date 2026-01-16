#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility
#pragma pack(1)

#include "sav.h"

// --- Static constructors --- //
unsigned int cSav::index_count_ = 0;
char cSav::index_header_[] = { '\x00', '\x00', '\x00', '\x00', '\x16', '\x00', '\x00', '\x00' }; // This appears to be the defaul index header for a v3.0.4 sav file
unsigned int cSav::sav_pos_start_ = 414;	// The first sub-file is always located at byte 414


/* ======================== */
/*      CLASS FUNCTIONS     */
/* ======================== */

// --- Public constructor when loading sub-files via sav_index.csv --- //
cSav::cSav(const std::string &name, unsigned int &pos, const unsigned int &length)
{
	pos_start_ = pos;
	pos_end_ = pos + length - 1;	// The final byte is located 1 byte less than the length (e.g. if located at x01 and the length is 2, the pos_end_ is x02)
	length_ = length;
	name_str_ = name;

	// Strncpy_s is used to convert the string to a char[] array.
	// The original EHM database uses hex code 'CD' to represent blank bytes after the null terminator of the string. Therefore we can use memset to set the char[] array to 'CD' before copying the string from the buffer.
	memset(name_,'\x00', SAV_INDEX_LETTER_LENGTH);
	strncpy_s(name_, SAV_INDEX_LETTER_LENGTH, name_str_.c_str(), strlen(name_str_.c_str()));

	// Read the sub-file and store in the class
	std::fstream file(name_str_, std::ios::in | std::ios::binary);

	// Calculate file size
	file.seekg (0, std::ios::end);
	std::streamoff filesize = file.tellg();
	file.seekg (0, std::ios::beg);

	// Buffer the raw data to an array
	char *buffer = new char[length];
	file.read((char*)&buffer[0], length);

	// Copy the array to the vector and then delete the array
	raw_data_.resize(length);
	std::copy(buffer, buffer + length, raw_data_.begin());

	delete[] buffer;

	file.close();

	std::cout << std::setiosflags(std::ios::left) << std::setw(40) << name_str_ << std::setw(9) << length << std::setw(9) << raw_data_.size() << std::endl;

	return;
}

// --- Public constructor when loading from a sav --- //
cSav::cSav(const unsigned int &pos, const unsigned int &length, const char name[], std::fstream &file, unsigned short index)
{
	pos_start_ = pos;
	pos_end_ = pos + length - 1;	// The final byte is located 1 byte less than the length (e.g. if located at x01 and the length is 2, the pos_end_ is x02)
	length_ = length;
	memcpy(name_, name, SAV_INDEX_LETTER_LENGTH);
	name_str_ = name_;
	
	std::streamoff file_pos = file.tellg();

	if(length_ > 1)
	{
		// Buffer the raw data to an array
		unsigned char *buffer = new unsigned char[length];
		file.seekg(pos_start_, std::ios::beg);
		file.read((char*)&buffer[0], length);

		// Copy the array to the vector and then delete the array
		raw_data_.resize(length);
		std::copy(buffer, buffer + length, raw_data_.begin());

		delete[] buffer;
	}

	else if(length_ == 1)
	{
		char buffer;

		file.seekg(pos_start_, std::ios::beg);
		file.read((char*)&buffer, sizeof(buffer));

		raw_data_.push_back(buffer);
	}
	
	// Get substring to check whether the sub-file is a fixtures file
	std::string substr_fixtures = name_str_.substr(0, 8);

	if(name_str_ == "club.dat" || name_str_ == "nat_club.dat")
		ReadData(cClub::v, cClub::index, static_cast<int>(CLUB_DAT), 0, file, pos_start_, pos_end_, index, name_str_);
	
	else if(name_str_ == "club_comp.dat" || name_str_ == "nation_comp.dat")
		ReadData(cClubComp::v, cClubComp::index, static_cast<int>(CLUB_COMP_DAT), 0, file, pos_start_, pos_end_, index, name_str_);

	else if(name_str_ == "first_names.dat" || name_str_ == "second_names.dat")
		ReadData(cNames::v, cNames::index, static_cast<int>(NAMES_DAT), 0, file, pos_start_, pos_end_, index, name_str_);

	else if(name_str_ == "city.dat")
		ReadData(cCity::v, static_cast<int>(CITY_DAT), 0, file, pos_start_, pos_end_, index);

	else if(name_str_ == "contract.dat")
		ReadData(cContract::v, static_cast<int>(CONTRACT_DAT), 12, file, pos_start_, pos_end_, index);

	else if(substr_fixtures == "fixtures")
		ReadData(cFixtures::v, cFixtures::index, static_cast<int>(FIXTURES_TMP), 4, file, pos_start_, pos_end_, index, name_str_);

	else if(name_str_ == "HostCountry.tmp")
		ReadData(cHostCountry::v, static_cast<int>(HOST_COUNTRY_TMP), 2, file, pos_start_, pos_end_, index);

	else if(name_str_ == "iihf_rankings.dat")
	{
		unsigned int records_end = (pos_start_ + (IIHF_RANKINGS_DAT * 223) - 1);	// Only read the 223 records stored (the remainder of the file appears to be a separate file / set of data)
		ReadData(cIIHFRankings::v, static_cast<int>(IIHF_RANKINGS_DAT), 0, file, pos_start_, records_end, index);
	}

	else if(name_str_ == "nation.dat")
		ReadData(cNation::v, static_cast<int>(NATION_DAT), 0, file, pos_start_, pos_end_, index);

	else if(name_str_ == "officials.dat")
		ReadData(cOfficials::v, static_cast<int>(OFFICIALS_DAT), 0, file, pos_start_, pos_end_, index);

	else if(name_str_ == "player.dat")
		ReadData(cPlayer::v, static_cast<int>(PLAYER_DAT), 0, file, pos_start_, pos_end_, index);

	else if(name_str_ == "stadium.dat")
		ReadData(cStadium::v, static_cast<int>(STADIUM_DAT), 0, file, pos_start_, pos_end_, index);

	else if(name_str_ == "staff.dat")
		ReadData(cStaff::v, static_cast<int>(STAFF_DAT), 0, file, pos_start_, pos_end_, index);

	else if(name_str_ == "staff history.tmp")
		ReadData(cStaffHistory::v, static_cast<int>(STAFF_HISTORY_TMP), 0, file, pos_start_, pos_end_, index);
	
	// Return the file get pointer to the index ready for any further reading of the index
	file.seekg(file_pos, std::ios::beg);

	return;
}

// --- Extract sub-file from the sav and save it as a separate file --- //
bool cSav::Extract()
{
	std::string filename(name_);
	std::fstream file(filename, std::ios::out | std::ios::binary | std::ios::trunc);

	if(!file.is_open())
		return false;

	file.write((char *)&raw_data_[0], raw_data_.size());

	return true;
}

// --- Recalculate the start and end positions for an entry using the static sav_pos_start tracker --- //
void cSav::Reposition()
{
	length_ = raw_data_.size();	// Calcuate the size of the sub-file before re-calculating the start and end positions

	pos_start_ = sav_pos_start_;
	pos_end_ = pos_start_ + length_ - 1;	// The final byte is located 1 byte less than the length (e.g. if located at x01 and the length is 2, the pos_end_ is x02)

	sav_pos_start_ += length_;	// Increment the sav_pos_start tracker ready for the next position

	return;
}

// --- Write the contents of the raw_data_ vector to the sav file --- //
void cSav::Write(std::fstream &file)
{
	file.seekp(pos_start_, std::ios::beg);
	file.write(reinterpret_cast<char*>(&raw_data_[0]), raw_data_.size() * sizeof(raw_data_[0]));
}


/* ========================= */
/*      STATIC FUNCTIONS     */
/* ========================= */

// --- Export a table listing the sav index to csv --- //
bool cSav::IndexExport(std::vector<cSav> &vect)
{
	char d = ehm::DelimiterLocale();

	std::fstream csv("sav_index.csv", std::ios::out | std::ios::trunc);

	// Abort if the file cannot be opened
	if(!csv.is_open())
	{
		std::cout << "Unable to create sav_index.csv file" << std::endl;
		return false;
	}

	// CSV header row
	csv << "Sub-Filename" << d << "Length" << d << "Start" << d << "End" <<  std::endl;

	// Insert index data into csv file
	for(auto &itr : vect)
	{
		// Output non-hex values
		csv << std::dec << itr.name_str_ << d << itr.length_ << d;
	
		// Output hex values
		csv.setf (std::ios::showbase);
		csv << std::hex << itr.pos_start_ << d << itr.pos_end_ << std::endl;
	}

	csv.close();

	return true;
}

// --- Load sav_index.csv and merge the sub-files into a sav file --- //
bool cSav::MergeSav(const std::string &filename, std::vector<cSav> &vect)
{
	// csv string buffer
	std::vector<std::vector<std::string>> buffer;

	// Read the csv file
	ehm::ReadCSV("sav_index.csv", buffer, 4, 1);

	for(unsigned int i = 0; i < buffer.size(); ++i)
	{
		unsigned int length = atoi(buffer[i][1].c_str());

		// Read the hex value and convert to an unsigned int via string stream
		std::stringstream ss;
		unsigned int pos;
		ss << std::hex << buffer[i][2];
		ss >> pos;

		cSav sav(buffer[i][0], pos, length);
		vect.push_back(sav);
	}

	// Set the correct index count
	index_count_ = vect.size();

	// Recalculate the start and end positions for each sub-file (in case the sizes read from sav_index.csv are incorrect / out of date)
	for(auto itr : vect)
		itr.Reposition();

	// Write the sav file
	cSav::WriteSav(filename, vect);

	return true;
}

// --- Read raw data and put into a vector of classes (used for single files of one class type) --- //
template <typename T> void cSav::ReadData(std::vector<T> &v, int sz, int skip_bytes, std::fstream &file, unsigned int &pos_start, unsigned int &pos_end, unsigned short &i)
{
	T::index = i;	// Set the index number within the cSav vector
	
	file.seekg((pos_start + skip_bytes), std::ios::beg);	// Position the get pointer to the start position in the sav file and skip over any initial bytes that indicate the record count

	while(file.tellg() < (pos_end - sz + 2))	// By breaking the loop just before the end of pos_end, it avoids reading in junk data which is present at the end of contract.dat
	{
		T buffer;
		file.read((char*)&buffer, sz);
		v.push_back(buffer);
	}

	return;
}

// --- Read raw data and put into a vector of classes (used for multiple files of one class type - i.e. using a cSavIndex vector to track data locations) --- //
template <typename T> void cSav::ReadData(std::vector<T> &v, std::vector<cSavIndex> &index, int sz, int skip_bytes, std::fstream &file, unsigned int &pos_start, unsigned int &pos_end, unsigned short &i, std::string &filename)
{
	unsigned int start_index = v.size();	// Get the position for the first element in the vector

	file.seekg(pos_start + skip_bytes, std::ios::beg);	// Position the get pointer to the start position in the sav file and skip over any initial bytes that indicate the record count

	while(file.tellg() < (pos_end - sz + 2))	// By breaking the loop just before the end of pos_end, it avoids reading in junk data which is present at the end of contract.dat
	{
		T buffer;
		file.read((char*)&buffer, sz);
		v.push_back(buffer);
	}

	unsigned int end_index = (v.size() - 1);	// Get the position for the final element in the vector

	index.push_back(cSavIndex(filename, start_index, end_index, i));	// Add the sav index details to the vector

	return;
}

// --- Write a vector of classes to the correct sub-file raw vector, ready for writing back to the sav file --- //
template <typename T> void cSav::WriteData(std::vector<T> &v, std::vector<cSav> &sav, unsigned short &i)
{
	// Calculate the size (in bytes) of the vector (number of elements multiplied by the size of each vector element)
	unsigned int sz = v.size() * sizeof(T);

	// Clear the existing data fromraw vector
	sav[i].raw_data_.clear();
	
	// Create a char buffer array, copy the class vector to the array and then copy the array to the sav vector (and then delete the buffer array)
	unsigned char *buffer = new unsigned char[sz];	// Buffer
	memcpy(buffer, &v[0], sz);						// Copy class vector to buffer
	sav[i].raw_data_.assign(buffer, buffer + sz);	// Copy buffer to saw raw vector
	delete[] buffer;								// Delete the buffer
	
	return;
}

// --- Load a sav file and populate a vector of cSav class --- //
bool cSav::ReadSav(const std::string &filename, std::vector<cSav> &vect)
{
	std::cout << "Loading " << filename << "\t";
	
	std::fstream file(filename, std::ios::in | std::ios::binary);

	// Calculate file size
	file.seekg (0, std::ios::end);
	std::streamoff filesize = file.tellg();
	file.seekg (0, std::ios::beg);

	if(!file.is_open())
	{
		std::cout << "ERROR" << std::endl;
		return false;
	}

	// Get subfile index count
	file.read((char*)&index_header_, INDEX_IGNORE_DATA);
	file.read((char*)&index_count_, sizeof(index_count_));

	// Position the get pointer to the location of the first index record
	//file.seekg ((INDEX_IGNORE_DATA + 4), std::ios::beg);

	for(unsigned int i = 0; i < index_count_; ++i)
	{
		unsigned int pos;
		unsigned int length;
		char name[ SAV_INDEX_LETTER_LENGTH ];

		file.read((char*)&pos, sizeof(pos));		
		file.read((char*)&length, sizeof(length));
		file.read((char*)&name, SAV_INDEX_LETTER_LENGTH);

		vect.push_back(cSav::cSav(pos, length, name, file, static_cast<unsigned short>(i)));
	}

	file.close();

	std::cout << index_count_ << "\tDONE" << std::endl;

	return true;
}

// --- Write to the sav file --- //
bool cSav::WriteSav(const std::string &filename, std::vector<cSav> &vect)
{
	std::cout << "Creating " << filename << "..." << std::endl;

	std::fstream file(filename, std::ios::out | std::ios::binary | std::ios::trunc);

	std::cout << "Writing index..." << std::endl;

	// Write index header to sav
	file.write((char*)&index_header_, INDEX_IGNORE_DATA);
	file.write((char*)&index_count_, sizeof(index_count_));

	// Write index to sav
	for(unsigned long i = 0; i < vect.size(); ++i)
		file.write(reinterpret_cast<char*>(&vect[i]), SAV_INDEX_SZ);

	std::cout << "Writing sub-files..." << std::endl;

	// Write sub-files to sav
	for(auto itr : vect)
		itr.Write(file);

	file.close();

	std::cout << "DONE" << std::endl;

	return true;
}