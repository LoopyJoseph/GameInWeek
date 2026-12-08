// Fill out your copyright notice in the Description page of Project Settings.


#include "StationaryTargetGameModeBase.h"

void AStationaryTargetGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	GameInstanceRef = Cast<UAimTrainerGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	StartGame();
}

void AStationaryTargetGameModeBase::TimeUp()
{
	GameInstanceRef->RecentStationaryTargetScore = TargetsHit;
	float Accuracy = TargetsHit / (ShotsFired * 1.0f);
	GameInstanceRef->RecentStationaryTargetAccuracy = Accuracy;
	if (TargetsHit > GameInstanceRef->MaxStationaryTargetScore) {
		GameInstanceRef->MaxStationaryTargetScore = TargetsHit; 
		GameInstanceRef->MaxStationaryTargetAccuracy = Accuracy;
	}
	else if (TargetsHit == GameInstanceRef->MaxStationaryTargetScore && Accuracy > GameInstanceRef->MaxStationaryTargetAccuracy)
	{
		GameInstanceRef->MaxStationaryTargetAccuracy = Accuracy;
	}
	GameInstanceRef->SaveGame();
	UGameplayStatics::OpenLevel(GetWorld(), "L_Start");
}

void AStationaryTargetGameModeBase::StartGame()
{
	GameInstanceRef->MovementDisabled = true;
	GetWorld()->GetTimerManager().SetTimer(GameTimer, this, &AStationaryTargetGameModeBase::TimeUp, GameTime, false);//GameInstanceRef->GetDuration(), false);
}

float AStationaryTargetGameModeBase::GetGameTime()
{
	return GetWorld()->GetTimerManager().GetTimerRemaining(GameTimer);
}
