// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingBodyTargetGameModeBase.h"

void AMovingBodyTargetGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	GameInstanceRef = Cast<UAimTrainerGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	StartGame();
}

void AMovingBodyTargetGameModeBase::TimeUp()
{
	GameInstanceRef->RecentMovingBodyTargetScore = TargetsHit;
	float Accuracy = ShotsHit / (ShotsFired * 1.0f);
	GameInstanceRef->RecentMovingBodyTargetAccuracy = Accuracy;
	if (TargetsHit > GameInstanceRef->MaxMovingBodyTargetScore) {
		GameInstanceRef->MaxMovingBodyTargetScore = TargetsHit;
		GameInstanceRef->MaxMovingBodyTargetAccuracy = Accuracy;
	}
	else if (TargetsHit == GameInstanceRef->MaxMovingBodyTargetScore && Accuracy > GameInstanceRef->MaxMovingBodyTargetAccuracy)
	{
		GameInstanceRef->MaxMovingBodyTargetAccuracy = Accuracy;
	}
	GameInstanceRef->SaveGame();
	UGameplayStatics::OpenLevel(GetWorld(), "L_Start");
}

void AMovingBodyTargetGameModeBase::StartGame()
{
	GameInstanceRef->MovementDisabled = true;
	GetWorld()->GetTimerManager().SetTimer(GameTimer, this, &AMovingBodyTargetGameModeBase::TimeUp, GameTime, false);
}

float AMovingBodyTargetGameModeBase::GetGameTime()
{
	return GetWorld()->GetTimerManager().GetTimerRemaining(GameTimer);
}
