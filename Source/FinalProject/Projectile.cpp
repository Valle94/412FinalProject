// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"

#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AProjectile::AProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AProjectile::Explode()
{
	TArray<FOverlapResult> OverlapResults;									// The empty array of hit results from a sphere trace
	FCollisionShape CollisionShape = FCollisionShape::MakeSphere(ExplodeRadius);	// Make the sphere shape around our character
	FCollisionQueryParams QueryParams;										// Initialize some parameters for the Overlap Check
	QueryParams.AddIgnoredActor(this);										// Tell the overlap to ignore the Player actor. 

	bool bHit = GetWorld()->OverlapMultiByChannel(		// Create Sphere and determine hits
		OverlapResults,		// Where the results will be stored
		GetActorLocation(),			// Location to center the search sphere
		FQuat::Identity,	// Rotation of the search sphere; doesn't matter for a uniform shape
		ECC_WorldDynamic,	// The channel (layer) of objects to look for
		CollisionShape,		// The actual shape of the search
		QueryParams			// Additional parameters
	);

	if (bHit)
	{
		for (const FOverlapResult& Result : OverlapResults)		// Foreach result in our results array
		{

			AActor* OverlappedActor = Result.GetActor();
			UGameplayStatics::ApplyDamage(OverlappedActor, ExplodeDamage, OwnerController, this,
				UDamageType::StaticClass());
		}
	}


	UE_LOG(LogTemp, Display, TEXT("EXPLOSION!"));
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ExplosionParticleSystem,
		GetActorLocation(), GetActorRotation(), Scale);
	UGameplayStatics::PlaySoundAtLocation(GetWorld(), ExplodeSound, GetActorLocation());
	Destroy();
}

