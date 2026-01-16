#define WINVER 0x0501 // Enables Windows XP compatibility
#define _WIN32_WINNT_WINXP 0x0501 // Enables Windows XP compatibility


#include "main.h"

#pragma pack(1)

int main()
{
	// Resize the console window to 800x600
	HWND console = GetConsoleWindow();
	RECT r;
	GetWindowRect(console, &r);
	MoveWindow(console, r.left, r.top, 800, 600, TRUE);

	std::vector<cSav> sav;
	std::string filename = "save.sav";
	unsigned short opt;

	std::cout << "1) Extract sav file" << std::endl
			  << "2) Merge sub-files" << std::endl
			  << "3) Export data to csv" << std::endl
			  << "9) Read data (for testing)" << std::endl
			  << std::endl
			  << "Please enter your choice: ";

	std::cin >> opt;

	std::cout << std::endl;

	switch(opt)
	{
	// Extract a sav file into sub-files and generate sav_index.csv
	case 1:
		// Read the sav file
		cSav::ReadSav(filename, sav);
		// Extract the sub-files
		for(auto itr : sav)
		{
			itr.PrintInfo();
			itr.Extract();
		}
		// Generate sav_index.csv
		cSav::IndexExport(sav);
		break;

	// Merge sub-files into a sav using sav_index.csv
	case 2:
		cSav::MergeSav(filename, sav);
		break;

	// Export data to csv
	case 3:
		// Read the sav file
		cSav::ReadSav(filename, sav);
		cCity::ExportCSV();
		cClub::ExportCSV();
		cClubComp::ExportCSV();
		//cContract::ExportCSV();
		cFixtures::ExportCSV();
		cHostCountry::ExportCSV();
		cIIHFRankings::ExportCSV();
		cNation::ExportCSV();
		cOfficials::ExportCSV();
		cPlayer::ExportCSV();
		cStadium::ExportCSV();
		cStaff::ExportCSV();
		cStaffHistory::ExportCSV();
		break;

	// Read data (for testing)
	case 9:
		cSav::ReadSav(filename, sav);
		std::cout << static_cast<short>(cPlayer::v[0].Balance) << " " << static_cast<short>(cPlayer::v[0].Balance) << std::endl;
		std::cout << "Begin Function: " << cPlayer::v.size() << std::endl;
		//for(auto itr : cPlayer::v)
			cPlayer::v[0].TestChanges();
		std::cout << static_cast<short>(cPlayer::v[0].Balance) << " " << static_cast<short>(cPlayer::v[0].Balance) << std::endl;
		//cSav::WriteData(cPlayer::v, sav, cPlayer::index);
		std::cout << "End Function" << std::endl;
		//cSav::WriteSav(filename, sav);
		break;

	default:
		break;
	}

	// Write the data in the memory to the sav
	//cSav::WriteSav("test.sav", sav);

	// Save the club struct data to a separate file
	//cClub::WriteData();

	std::cout << std::endl << std::endl << "Press ENTER to close this window.";
	std::cin.ignore();
	std::cin.get();
	return 0;
}