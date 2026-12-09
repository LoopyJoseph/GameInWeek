// Fill out your copyright notice in the Description page of Project Settings.


#include "TargetSpawnArea.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"
// Sets default values
ATargetSpawnArea::ATargetSpawnArea()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ActorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Actor Mesh"));
	ActorMesh->SetupAttachment(RootComponent);

	//Create Invisable CollisionBox
	spawnBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Spawn Box"));
	spawnBox->SetupAttachment(ActorMesh);
	spawnBox->SetBoxExtent(FVector(200.0f, 200.0f, 120.0f));
	spawnBox->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	//StationaryTarget->SetActorRelativeLocation(FVector(0.0f,0.0f,0.0f);
}

// Called when the game starts or when spawned
void ATargetSpawnArea::BeginPlay()
{
	Super::BeginPlay();
	SpawnTarget();
}

// Called every frame
void ATargetSpawnArea::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATargetSpawnArea::SpawnTarget()
{
	if (TargetType == "Stationary")
	{
		AStationaryTarget* StationaryTarget = GetWorld()->SpawnActor<AStationaryTarget>(StationaryClass, UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin,spawnBox->Bounds.BoxExtent), FRotator(0.0f, 0.0f, 0.0f));
		StationaryTarget->SetOwner(this);

	}
	if (TargetType == "Moving")
	{
		AMovingTarget* MovingTarget = GetWorld()->SpawnActor<AMovingTarget>(MovingClass, UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin, spawnBox->Bounds.BoxExtent), FRotator(0.0f, 0.0f, 0.0f));
		MovingTarget->TargetLocation = UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin, spawnBox->Bounds.BoxExtent);
		MovingTarget->SetOwner(this);
	}
	if (TargetType == "Static Body")
	{
		AStaticBodyTarget* StaticBodyTarget = GetWorld()->SpawnActor<AStaticBodyTarget>(StaticBodyClass, UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin, spawnBox->Bounds.BoxExtent), FRotator(0.0f, 0.0f, 0.0f));
		StaticBodyTarget->SetOwner(this);
	}
	if (TargetType == "Moving Body")
	{
		AMovingBodyTarget* MovingBodyTarget = GetWorld()->SpawnActor<AMovingBodyTarget>(MovingBodyClass, UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin, spawnBox->Bounds.BoxExtent), FRotator(0.0f, 0.0f, 0.0f));
		MovingBodyTarget->TargetLocation = UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin, spawnBox->Bounds.BoxExtent);
		MovingBodyTarget->SetOwner(this);
	}
	if (TargetType == "Static Sign")
	{
		AStaticTargetSign* StationaryTargetSign = GetWorld()->SpawnActor<AStaticTargetSign>(StationarySignClass, UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin, spawnBox->Bounds.BoxExtent), FRotator(0.0f, 0.0f, 0.0f));
		StationaryTargetSign->SetOwner(this);

	}
	if (TargetType == "Moving Sign")
	{
		AMovingTargetSign* MovingTargetSign = GetWorld()->SpawnActor<AMovingTargetSign>(MovingSignClass, UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin, spawnBox->Bounds.BoxExtent), FRotator(0.0f, 0.0f, 0.0f));
		MovingTargetSign->TargetLocation = UKismetMathLibrary::RandomPointInBoundingBox(spawnBox->Bounds.Origin, spawnBox->Bounds.BoxExtent);
		MovingTargetSign->SetOwner(this);
	}
}

