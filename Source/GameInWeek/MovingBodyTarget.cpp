// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingBodyTarget.h"
#include "TargetSpawnArea.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"
// Sets default values
AMovingBodyTarget::AMovingBodyTarget()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head Mesh"));
	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body Mesh"));
	BodyMesh->SetupAttachment(RootComponent);
	HeadMesh->SetupAttachment(BodyMesh);
}

// Called when the game starts or when spawned
void AMovingBodyTarget::BeginPlay()
{
	Super::BeginPlay();
	GameModeRef = Cast<AMovingBodyTargetGameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
}

float AMovingBodyTarget::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Health -= DamageAmount;
	if (Health <= 0)
	{
		GameModeRef->TargetsHit += 1;
		ATargetSpawnArea* Spawner = Cast<ATargetSpawnArea>(GetOwner());
		if (Spawner)
		{
			Spawner->SpawnTarget();
		}
		Destroy();
	}
	return DamageAmount;
}

// Called every frame
void AMovingBodyTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector TargetPositionVector = TargetLocation + FVector(0.0f, 0.0f, 60.0f);
	FVector PositionVector = GetActorLocation();

	SetActorLocation(FMath::VInterpConstantTo(PositionVector, TargetPositionVector, DeltaTime, InterpSpeed));

	if (PositionVector == TargetPositionVector)
	{
		NewTarget();
	}

}

void AMovingBodyTarget::NewTarget()
{
	ATargetSpawnArea* Spawner = Cast<ATargetSpawnArea>(GetOwner());
	if (Spawner)
	{
		TargetLocation = UKismetMathLibrary::RandomPointInBoundingBox(Spawner->spawnBox->Bounds.Origin, Spawner->spawnBox->Bounds.BoxExtent);
	}
}

