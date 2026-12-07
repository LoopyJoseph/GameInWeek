// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingTarget.h"
#include "TargetSpawnArea.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"
// Sets default values
AMovingTarget::AMovingTarget()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TargetMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Target Mesh"));
	RootComponent = TargetMesh;
	NewTarget();
}

// Called when the game starts or when spawned
void AMovingTarget::BeginPlay()
{
	Super::BeginPlay();
	GameModeRef = Cast<AMovingTargetGameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
	NewTarget();
}

float AMovingTarget::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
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
void AMovingTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//FVector ForwardVector = GetActorForwardVector(); //already nomalised
	FVector TargetPositionVector = TargetLocation;
	FVector PositionVector = GetActorLocation();
	//FVector PosToTargetVector = TargetPositionVector - PositionVector;
	//PosToTargetVector.Normalize(); //this vector must be explicitly normalised
	//float DirectionDotProduct = FVector::DotProduct(PosToTargetVector, ForwardVector);
	SetActorLocation(FMath::VInterpConstantTo( PositionVector, TargetPositionVector, DeltaTime, InterpSpeed));
	
	if (PositionVector == TargetPositionVector)
	{
		NewTarget();
	}
}

void AMovingTarget::NewTarget()
{
	ATargetSpawnArea* Spawner = Cast<ATargetSpawnArea>(GetOwner());
	if (Spawner)
	{
		TargetLocation = UKismetMathLibrary::RandomPointInBoundingBox(Spawner->spawnBox->Bounds.Origin, Spawner->spawnBox->Bounds.BoxExtent);
	}
}
