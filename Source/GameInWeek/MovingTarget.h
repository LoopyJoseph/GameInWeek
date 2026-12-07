// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StationaryTargetGameModeBase.h"
#include "MovingTargetGameModeBase.h"
#include "MovingTarget.generated.h"

UCLASS()
class GAMEINWEEK_API AMovingTarget : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingTarget();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FVector TargetLocation = FVector(1.0f,1.0f,1.0f);
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float InterpSpeed = 1.0f;
private:
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* TargetMesh;
	UPROPERTY()
	AMovingTargetGameModeBase* GameModeRef;

	UFUNCTION(BlueprintCallable)
	void NewTarget();
};
