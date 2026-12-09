// Fill out your copyright notice in the Description page of Project Settings.


#include "AimTrainerGameInstance.h"
#include <fstream>
#include <filesystem>
#include <vector>

void UAimTrainerGameInstance::SaveGame()
{
	if (Username != "")
	{
		std::string const SUsername = TCHAR_TO_UTF8(*Username);
		std::string path = "C:/Aim Trainer/Usernames/" + SUsername + "/Settings";
		std::string pathfile = "C:/Aim Trainer/Usernames/" + SUsername + "/Settings/settings.txt";
		std::filesystem::create_directories(path);
		std::fstream SettingsFile;
		SettingsFile.open(pathfile, std::ios_base::out);
		SettingsFile << TCHAR_TO_UTF8(*CrosshairString) << "\n";

		SettingsFile << RecentStationaryTargetScore << "\n";
		SettingsFile << MaxStationaryTargetScore << "\n";
		SettingsFile << RecentStationaryTargetAccuracy << "\n";
		SettingsFile << MaxStationaryTargetAccuracy << "\n";

		SettingsFile << FlashOff << "\n";

		SettingsFile << RecentMovingTargetScore << "\n";
		SettingsFile << MaxMovingTargetScore << "\n";
		SettingsFile << RecentMovingTargetAccuracy << "\n";
		SettingsFile << MaxMovingTargetAccuracy << "\n";

		SettingsFile << RecentStationaryBodyTargetScore << "\n";
		SettingsFile << MaxStationaryBodyTargetScore << "\n";
		SettingsFile << RecentStationaryBodyTargetAccuracy << "\n";
		SettingsFile << MaxStationaryBodyTargetAccuracy << "\n";

		SettingsFile << RecentMovingBodyTargetScore << "\n";
		SettingsFile << MaxMovingBodyTargetScore << "\n";
		SettingsFile << RecentMovingBodyTargetAccuracy << "\n";
		SettingsFile << MaxMovingBodyTargetAccuracy << "\n";

		SettingsFile << RecentStationaryTargetSignScore << "\n";
		SettingsFile << MaxStationaryTargetSignScore << "\n";
		SettingsFile << RecentStationaryTargetSignAccuracy << "\n";
		SettingsFile << MaxStationaryTargetSignAccuracy << "\n";

		SettingsFile << RecentMovingTargetSignScore << "\n";
		SettingsFile << MaxMovingTargetSignScore << "\n";
		SettingsFile << RecentMovingTargetSignAccuracy << "\n";
		SettingsFile << MaxMovingTargetSignAccuracy << "\n";

		SettingsFile << MasterVolume << "\n";
		SettingsFile << WeaponsVolume << "\n";
		SettingsFile << UIVolume << "\n";
		SettingsFile << ImpactVolume << "\n";

		SettingsFile << AimSensitivity << "\n";
		SettingsFile << TCHAR_TO_UTF8(*ScreenResolution) << "\n";
		/*SettingsFile << GameInstanceRef->GetRandomChance() << "\n";
		SettingsFile << GameInstanceRef->GetDuration() << "\n";
		SettingsFile << GameInstanceRef->GetMasterVolume() << "\n";
		SettingsFile << GameInstanceRef->GetWeaponsVolume() << "\n";
		SettingsFile << GameInstanceRef->GetUIVolume() << "\n";
		SettingsFile << GameInstanceRef->GetImpactVolume() << "\n";
		SettingsFile << GameInstanceRef->FlashOff << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->ForwardsKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->BackwardsKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->LeftKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->RightKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->JumpKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->FireKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->IronsightKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->FirstPersonKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->ThirdPersonKey.GetFName().ToString()) << "\n";
		SettingsFile << TCHAR_TO_UTF8(*GameInstanceRef->PawnToggleKey.GetFName().ToString()) << "\n";
		SettingsFile << GameInstanceRef->DisableKeyHelp << "\n";*/
		SettingsFile.close();
	}
}

bool UAimTrainerGameInstance::OpenGame()
{
	std::string const SUsername = TCHAR_TO_UTF8(*Username);
	if (Username == "") { return false; }
	std::string pathfile = "C:/Aim Trainer/Usernames/" + SUsername + "/Settings/settings.txt";
	if (!std::filesystem::exists(pathfile)) { return false; }
	std::string myText;
	std::vector<std::string> settings;
	std::ifstream ReadFile(pathfile);
	while (getline(ReadFile, myText))
	{
		settings.push_back(myText);
	}
	ReadFile.close();
	CrosshairString = FString(settings[0].c_str());
	RecentStationaryTargetScore = stoi(settings[1]);
	MaxStationaryTargetScore = stoi(settings[2]);
	RecentStationaryTargetAccuracy = stof(settings[3]);
	MaxStationaryTargetAccuracy = stof(settings[4]);
	if (stoi(settings[5]) == 0)
	{
		FlashOff = false;
	}
	else
	{
		FlashOff = true;
	}
	RecentMovingTargetScore = stoi(settings[6]);
	MaxMovingTargetScore = stoi(settings[7]);
	RecentMovingTargetAccuracy = stof(settings[8]);
	MaxMovingTargetAccuracy = stof(settings[9]);

	RecentStationaryBodyTargetScore = stoi(settings[10]);
	MaxStationaryBodyTargetScore = stoi(settings[11]);
	RecentStationaryBodyTargetAccuracy = stof(settings[12]);
	MaxStationaryBodyTargetAccuracy = stof(settings[13]);

	RecentMovingBodyTargetScore = stoi(settings[14]);
	MaxMovingBodyTargetScore = stoi(settings[15]);
	RecentMovingBodyTargetAccuracy = stof(settings[16]);
	MaxMovingBodyTargetAccuracy = stof(settings[17]);
	
	RecentStationaryTargetSignScore = stoi(settings[18]);
	MaxStationaryTargetSignScore = stoi(settings[19]);
	RecentStationaryTargetSignAccuracy = stof(settings[20]);
	MaxStationaryTargetSignAccuracy = stof(settings[21]);

	RecentMovingTargetSignScore = stoi(settings[22]);
	MaxMovingTargetSignScore = stoi(settings[23]);
	RecentMovingTargetSignAccuracy = stof(settings[24]);
	MaxMovingTargetSignAccuracy = stof(settings[25]);

	MasterVolume = stof(settings[26]);
	WeaponsVolume = stof(settings[27]);
	UIVolume = stof(settings[28]);
	ImpactVolume = stof(settings[29]);

	AimSensitivity = stof(settings[30]);
	ScreenResolution = FString(settings[31].c_str());

	return true;
}
