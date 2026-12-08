// Fill out your copyright notice in the Description page of Project Settings.


#include "StaticBodyTarget.h"
#include "TargetSpawnArea.h"
// Sets default values
AStaticBodyTarget::AStaticBodyTarget()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head Mesh"));
	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body Mesh"));
	BodyMesh->SetupAttachment(RootComponent);
	HeadMesh->SetupAttachment(BodyMesh);

}

// Called when the game starts or when spawned
void AStaticBodyTarget::BeginPlay()
{
	Super::BeginPlay();
	GameModeRef = Cast<AStaticBodyTargetGameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
	
}

float AStaticBodyTarget::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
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
void AStaticBodyTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

