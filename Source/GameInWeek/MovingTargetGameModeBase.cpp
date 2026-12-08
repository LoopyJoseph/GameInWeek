// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingTargetGameModeBase.h"

void AMovingTargetGameModeBase::BeginPlay()
{
    Super::BeginPlay();
    GameInstanceRef = Cast<UAimTrainerGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
    StartGame();
}

void AMovingTargetGameModeBase::TimeUp()
{
	GameInstanceRef->RecentMovingTargetScore = TargetsHit;
	float Accuracy = TargetsHit / (ShotsFired * 1.0f);
	GameInstanceRef->RecentMovingTargetAccuracy = Accuracy;
	if (TargetsHit > GameInstanceRef->MaxMovingTargetScore) {
		GameInstanceRef->MaxMovingTargetScore = TargetsHit;
		GameInstanceRef->MaxMovingTargetAccuracy = Accuracy;
	}
	else if (TargetsHit == GameInstanceRef->MaxMovingTargetScore && Accuracy > GameInstanceRef->MaxMovingTargetAccuracy)
	{
		GameInstanceRef->MaxMovingTargetAccuracy = Accuracy;
	}
	GameInstanceRef->SaveGame();
	UGameplayStatics::OpenLevel(GetWorld(), "L_Start");
}

void AMovingTargetGameModeBase::StartGame()
{
	GameInstanceRef->MovementDisabled = true;
	GetWorld()->GetTimerManager().SetTimer(GameTimer, this, &AMovingTargetGameModeBase::TimeUp, GameTime, false);
}

float AMovingTargetGameModeBase::GetGameTime()
{
	return GetWorld()->GetTimerManager().GetTimerRemaining(GameTimer);
}
