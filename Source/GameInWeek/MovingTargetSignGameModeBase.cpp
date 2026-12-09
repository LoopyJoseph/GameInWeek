// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingTargetSignGameModeBase.h"

void AMovingTargetSignGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	GameInstanceRef = Cast<UAimTrainerGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	StartGame();
}

void AMovingTargetSignGameModeBase::TimeUp()
{
	GameInstanceRef->RecentMovingTargetSignScore = Score;
	float Accuracy = TargetsHit / (ShotsFired * 1.0f);
	GameInstanceRef->RecentMovingTargetSignAccuracy = Accuracy;
	if (Score > GameInstanceRef->MaxMovingTargetSignScore) {
		GameInstanceRef->MaxMovingTargetSignScore = Score;
		GameInstanceRef->MaxMovingTargetSignAccuracy = Accuracy;
	}
	else if (Score == GameInstanceRef->MaxMovingTargetSignScore && Accuracy > GameInstanceRef->MaxMovingTargetSignAccuracy)
	{
		GameInstanceRef->MaxMovingTargetSignAccuracy = Accuracy;
	}
	GameInstanceRef->SaveGame();
	UGameplayStatics::OpenLevel(GetWorld(), "L_Start");
}

void AMovingTargetSignGameModeBase::StartGame()
{
	GameInstanceRef->MovementDisabled = true;
	GetWorld()->GetTimerManager().SetTimer(GameTimer, this, &AMovingTargetSignGameModeBase::TimeUp, GameTime, false);//GameInstanceRef->GetDuration(), false);
}

float AMovingTargetSignGameModeBase::GetGameTime()
{
	return GetWorld()->GetTimerManager().GetTimerRemaining(GameTimer);
}
