// Fill out your copyright notice in the Description page of Project Settings.


#include "StaticTargetSignGameModeBase.h"


void AStaticTargetSignGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	GameInstanceRef = Cast<UAimTrainerGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	StartGame();
}

void AStaticTargetSignGameModeBase::TimeUp()
{
	GameInstanceRef->RecentStationaryTargetSignScore = Score;
	float Accuracy = TargetsHit / (ShotsFired * 1.0f);
	GameInstanceRef->RecentStationaryTargetSignAccuracy = Accuracy;
	if (Score > GameInstanceRef->MaxStationaryTargetSignScore) {
		GameInstanceRef->MaxStationaryTargetSignScore = Score;
		GameInstanceRef->MaxStationaryTargetSignAccuracy = Accuracy;
	}
	else if (Score == GameInstanceRef->MaxStationaryTargetSignScore && Accuracy > GameInstanceRef->MaxStationaryTargetSignAccuracy)
	{
		GameInstanceRef->MaxStationaryTargetSignAccuracy = Accuracy;
	}
	GameInstanceRef->SaveGame();
	UGameplayStatics::OpenLevel(GetWorld(), "L_Start");
}

void AStaticTargetSignGameModeBase::StartGame()
{
	GameInstanceRef->MovementDisabled = true;
	GetWorld()->GetTimerManager().SetTimer(GameTimer, this, &AStaticTargetSignGameModeBase::TimeUp, GameTime, false);//GameInstanceRef->GetDuration(), false);
}

float AStaticTargetSignGameModeBase::GetGameTime()
{
	return GetWorld()->GetTimerManager().GetTimerRemaining(GameTimer);
}
