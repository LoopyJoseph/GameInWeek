// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "AimTrainerGameInstance.h"
#include "MovingBodyTargetGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class GAMEINWEEK_API AMovingBodyTargetGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:
	FTimerHandle GameTimer;
	UFUNCTION()
	void TimeUp();
	UFUNCTION(BlueprintCallable)
	void StartGame();
	UFUNCTION(BlueprintCallable)
	float GetGameTime();

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int TargetsHit = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int ShotsFired = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int ShotsHit = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float GameTime = 60.0f;
	UPROPERTY()
	UAimTrainerGameInstance* GameInstanceRef;
};
