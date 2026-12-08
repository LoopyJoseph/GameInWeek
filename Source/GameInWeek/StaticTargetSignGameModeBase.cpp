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
	GameInstanceRef->RecentStationaryTargetScore = TargetsHit;
	float Accuracy = TargetsHit / (ShotsFired * 1.0f);
	GameInstanceRef->RecentStationaryTargetAccuracy = Accuracy;
	if (TargetsHit > GameInstanceRef->MaxStationaryTargetScore) {
		GameInstanceRef->MaxStationaryTargetScore = TargetsHit;
		GameInstanceRef->MaxStationaryTargetAccuracy = Accuracy;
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
