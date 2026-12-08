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
