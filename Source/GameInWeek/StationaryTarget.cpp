// Fill out your copyright notice in the Description page of Project Settings.


#include "StationaryTarget.h"
#include "TargetSpawnArea.h"
// Sets default values
AStationaryTarget::AStationaryTarget()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TargetMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Target Mesh"));
	RootComponent = TargetMesh;
}

// Called when the game starts or when spawned
void AStationaryTarget::BeginPlay()
{
	Super::BeginPlay();
	GameModeRef = Cast<AStationaryTargetGameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
}

float AStationaryTarget::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	GameModeRef->TargetsHit += 1;
	ATargetSpawnArea* Spawner = Cast<ATargetSpawnArea>(GetOwner());
	if (Spawner)
	{
		Spawner->SpawnTarget();
	}
	Destroy();
	return DamageAmount;
}

// Called every frame
void AStationaryTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

