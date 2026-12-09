// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"
#include "StationaryTarget.h"
#include "MovingTarget.h"
#include "StaticBodyTarget.h"
#include "MovingBodyTarget.h"
#include "StaticTargetSign.h"
#include "MovingTargetSign.h"
#include "TargetSpawnArea.generated.h"

UCLASS()
class GAMEINWEEK_API ATargetSpawnArea : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATargetSpawnArea();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UFUNCTION(BlueprintCallable)
	void SpawnTarget();


	UPROPERTY(EditAnywhere)
	TSubclassOf<AStationaryTarget> StationaryClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AMovingTarget> MovingClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AStaticBodyTarget> StaticBodyClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AMovingBodyTarget> MovingBodyClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AStaticTargetSign> StationarySignClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AMovingTargetSign> MovingSignClass;
	UPROPERTY(EditAnywhere)
	FString TargetType;
	UPROPERTY(EditAnywhere)
	UBoxComponent* spawnBox;

private:
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* ActorMesh;


};
