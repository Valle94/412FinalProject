// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

#include "Projectile.generated.h"

UCLASS()
class FINALPROJECT_API AProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void Explode();

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* ExplosionParticleSystem;

	UPROPERTY(EditAnywhere)
	USoundBase* ExplodeSound;

	UPROPERTY(EditAnywhere)
	float ExplodeRadius = 200;

	UPROPERTY(EditAnywhere)
	float ExplodeDamage = 100.0f;

	UPROPERTY(EditAnywhere)
	FVector Scale = FVector(2.0f, 2.0f, 2.0f);

	AController* OwnerController;

};
