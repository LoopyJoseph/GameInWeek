// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingTargetSign.h"
#include "TargetSpawnArea.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"
// Sets default values
AMovingTargetSign::AMovingTargetSign()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Ring1Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ring1 Mesh"));
	RootComponent = Ring1Mesh;
	Ring2Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ring2 Mesh"));
	Ring2Mesh->SetupAttachment(Ring1Mesh);
	Ring3Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ring3 Mesh"));
	Ring3Mesh->SetupAttachment(Ring2Mesh);
}

// Called when the game starts or when spawned
void AMovingTargetSign::BeginPlay()
{
	Super::BeginPlay();
	GameModeRef = Cast<AMovingTargetSignGameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
	
}

float AMovingTargetSign::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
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
void AMovingTargetSign::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector TargetPositionVector = TargetLocation;
	FVector PositionVector = GetActorLocation();

	SetActorLocation(FMath::VInterpConstantTo(PositionVector, TargetPositionVector, DeltaTime, InterpSpeed));

	if (PositionVector == TargetPositionVector)
	{
		NewTarget();
	}
}

void AMovingTargetSign::NewTarget()
{
	ATargetSpawnArea* Spawner = Cast<ATargetSpawnArea>(GetOwner());
	if (Spawner)
	{
		TargetLocation = UKismetMathLibrary::RandomPointInBoundingBox(Spawner->spawnBox->Bounds.Origin, Spawner->spawnBox->Bounds.BoxExtent);
	}
}
