// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "AimTrainerGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class GAMEINWEEK_API UAimTrainerGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	//-----------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int RecentStationaryTargetScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int MaxStationaryTargetScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float RecentStationaryTargetAccuracy = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxStationaryTargetAccuracy = 0;
	//-----------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int RecentMovingTargetScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int MaxMovingTargetScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float RecentMovingTargetAccuracy = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxMovingTargetAccuracy = 0;
	//-----------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int RecentStationaryBodyTargetScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int MaxStationaryBodyTargetScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float RecentStationaryBodyTargetAccuracy = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxStationaryBodyTargetAccuracy = 0;
	//-----------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int RecentMovingBodyTargetScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int MaxMovingBodyTargetScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float RecentMovingBodyTargetAccuracy = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxMovingBodyTargetAccuracy = 0;
	//-----------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int RecentStationaryTargetSignScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int MaxStationaryTargetSignScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float RecentStationaryTargetSignAccuracy = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxStationaryTargetSignAccuracy = 0;
	//-----------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int RecentMovingTargetSignScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int MaxMovingTargetSignScore = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float RecentMovingTargetSignAccuracy = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxMovingTargetSignAccuracy = 0;
	//-----------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float AimSensitivity = 1.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MasterVolume = 100.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float WeaponsVolume = 100.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float UIVolume = 100.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float ImpactVolume = 100.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString Username = "";
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString CrosshairString = "";
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString LastGameType = "";
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString ScreenResolution = "1920x1080";
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool PlayingGame = false;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool MovementDisabled = false;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool FlashOff = false;
	//-----------------------------------------------------------------------
	UFUNCTION(BlueprintCallable)
	void SaveGame();
	UFUNCTION(BlueprintCallable)
	bool OpenGame();
};
