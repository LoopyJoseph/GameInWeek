// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "AimTrainerGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "Sound/SoundBase.h"
#include "MenuPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class GAMEINWEEK_API AMenuPlayerController : public APlayerController
{
	GENERATED_BODY()
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void NextUISound();
public:
	FTimerHandle SoundTimer;
	bool CanSound = true;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> HUDClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> SettingsClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> UsernameClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> StationaryTargetClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> MovingTargetClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> StaticBodyTargetClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> MovingBodyTargetClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> StaticTargetSignClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> MovingTargetSignClass;
	UPROPERTY()
	UUserWidget* MenuHUD;
	UPROPERTY()
	UAimTrainerGameInstance* GameInstanceRef;
	UPROPERTY(EditAnywhere)
	USoundBase* UISound;
	UPROPERTY(EditAnywhere)
	float SoundTime = 0.1f;
	UFUNCTION(BlueprintCallable)
	void ToggleNextUI(TSubclassOf<UUserWidget> NextUI);
	UFUNCTION(BlueprintCallable)
	void SetMasterVolume(float Value);
	UFUNCTION(BlueprintCallable)
	void SetWeaponsVolume(float Value);
	UFUNCTION(BlueprintCallable)
	void SetUIVolume(float Value);
	UFUNCTION(BlueprintCallable)
	void SetImpactVolume(float Value);
	UFUNCTION(BlueprintCallable)
	void SetSensitivity(float Value);

};
