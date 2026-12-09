// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuPlayerController.h"

void AMenuPlayerController::BeginPlay()
{
	GameInstanceRef = Cast<UAimTrainerGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (!GameInstanceRef->PlayingGame)
	{
		Super::BeginPlay();
		MenuHUD = CreateWidget(this, UsernameClass);
		if (MenuHUD != nullptr) {
			MenuHUD->AddToViewport();
		}
	}
	else
	{
		if (GameInstanceRef->LastGameType == "Stationary Target")
		{
			Super::BeginPlay();
			MenuHUD = CreateWidget(this, StationaryTargetClass);
			if (MenuHUD != nullptr) {
				MenuHUD->AddToViewport();
			}
		}
		else if (GameInstanceRef->LastGameType == "Moving Target")
		{
			Super::BeginPlay();
			MenuHUD = CreateWidget(this, MovingTargetClass);
			if (MenuHUD != nullptr) {
				MenuHUD->AddToViewport();
			}
		}
		else if (GameInstanceRef->LastGameType == "Static Body")
		{
			Super::BeginPlay();
			MenuHUD = CreateWidget(this, StaticBodyTargetClass);
			if (MenuHUD != nullptr) {
				MenuHUD->AddToViewport();
			}
		}
		else if (GameInstanceRef->LastGameType == "Moving Body")
		{
			Super::BeginPlay();
			MenuHUD = CreateWidget(this, MovingBodyTargetClass);
			if (MenuHUD != nullptr) {
				MenuHUD->AddToViewport();
			}
		}
		else if (GameInstanceRef->LastGameType == "Static Sign")
		{
			Super::BeginPlay();
			MenuHUD = CreateWidget(this, StaticTargetSignClass);
			if (MenuHUD != nullptr) {
				MenuHUD->AddToViewport();
			}
		}
		else if (GameInstanceRef->LastGameType == "Moving Sign")
		{
			Super::BeginPlay();
			MenuHUD = CreateWidget(this, MovingTargetSignClass);
			if (MenuHUD != nullptr) {
				MenuHUD->AddToViewport();
			}
		}
		else
		{
			Super::BeginPlay();
			MenuHUD = CreateWidget(this, HUDClass);
			if (MenuHUD != nullptr) {
				MenuHUD->AddToViewport();
			}
		}
	}
}

void AMenuPlayerController::NextUISound()
{
	CanSound = true;
}

void AMenuPlayerController::ToggleNextUI(TSubclassOf<UUserWidget> NextUI)
{
	MenuHUD->RemoveFromParent();
	MenuHUD = CreateWidget(this, NextUI);
	if (MenuHUD != nullptr) {
		MenuHUD->AddToViewport();
	}
}

void AMenuPlayerController::SetMasterVolume(float Value)
{
	if (CanSound)
	{
		CanSound = false;
		GetWorld()->GetTimerManager().SetTimer(SoundTimer, this, &AMenuPlayerController::NextUISound, SoundTime, false);
		UGameplayStatics::PlaySound2D(GetWorld(), UISound);
	}
	GameInstanceRef->MasterVolume = Value;
}

void AMenuPlayerController::SetWeaponsVolume(float Value)
{
	if (CanSound)
	{
		CanSound = false;
		GetWorld()->GetTimerManager().SetTimer(SoundTimer, this, &AMenuPlayerController::NextUISound, SoundTime, false);
		UGameplayStatics::PlaySound2D(GetWorld(), UISound);
	}
	GameInstanceRef->WeaponsVolume = Value;
}

void AMenuPlayerController::SetUIVolume(float Value)
{
	if (CanSound)
	{
		CanSound = false;
		GetWorld()->GetTimerManager().SetTimer(SoundTimer, this, &AMenuPlayerController::NextUISound, SoundTime, false);
		UGameplayStatics::PlaySound2D(GetWorld(), UISound);
	}
	GameInstanceRef->UIVolume = Value;
}

void AMenuPlayerController::SetImpactVolume(float Value)
{
	if (CanSound)
	{
		CanSound = false;
		GetWorld()->GetTimerManager().SetTimer(SoundTimer, this, &AMenuPlayerController::NextUISound, SoundTime, false);
		UGameplayStatics::PlaySound2D(GetWorld(), UISound);
	}
	GameInstanceRef->ImpactVolume = Value;
}

void AMenuPlayerController::SetSensitivity(float Value)
{
	if (CanSound)
	{
		CanSound = false;
		GetWorld()->GetTimerManager().SetTimer(SoundTimer, this, &AMenuPlayerController::NextUISound, SoundTime, false);
		UGameplayStatics::PlaySound2D(GetWorld(), UISound);
	}
	GameInstanceRef->AimSensitivity = Value;
}


