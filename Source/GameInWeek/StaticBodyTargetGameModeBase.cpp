// Fill out your copyright notice in the Description page of Project Settings.


#include "StaticBodyTargetGameModeBase.h"

void AStaticBodyTargetGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	GameInstanceRef = Cast<UAimTrainerGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	StartGame();
}

void AStaticBodyTargetGameModeBase::TimeUp()
{
	GameInstanceRef->RecentStationaryBodyTargetScore = TargetsHit;
	float Accuracy = ShotsHit / (ShotsFired * 1.0f);
	GameInstanceRef->RecentStationaryBodyTargetAccuracy = Accuracy;
	if (TargetsHit > GameInstanceRef->MaxStationaryBodyTargetScore) {
		GameInstanceRef->MaxStationaryBodyTargetScore = TargetsHit;
		GameInstanceRef->MaxStationaryBodyTargetAccuracy = Accuracy;
	}
	else if (TargetsHit == GameInstanceRef->MaxStationaryBodyTargetScore && Accuracy > GameInstanceRef->MaxStationaryBodyTargetAccuracy)
	{
		GameInstanceRef->MaxStationaryBodyTargetAccuracy = Accuracy;
	}
	GameInstanceRef->SaveGame();
	UGameplayStatics::OpenLevel(GetWorld(), "L_Start");
}

void AStaticBodyTargetGameModeBase::StartGame()
{
	GameInstanceRef->MovementDisabled = true;
	GetWorld()->GetTimerManager().SetTimer(GameTimer, this, &AStaticBodyTargetGameModeBase::TimeUp, GameTime, false);
}

float AStaticBodyTargetGameModeBase::GetGameTime()
{
	return GetWorld()->GetTimerManager().GetTimerRemaining(GameTimer);
}
