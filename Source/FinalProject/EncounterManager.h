// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FinalProjectCharacter.h"
#include "EndZone.h"
#include "IGMenuWidget.h"
#include "EncounterManager.generated.h"

UCLASS()
class FINALPROJECT_API AEncounterManager : public AActor
{
	GENERATED_BODY()

public:
	AEncounterManager();

protected:
	virtual void BeginPlay() override;


public:
	UFUNCTION(BlueprintCallable)
	void HandleEnemyDied(AFinalProjectCharacter* DeadEnemy);

	UFUNCTION(BlueprintCallable)
	void HandlePlayerDied();

	UPROPERTY(EditInstanceOnly, Category = "Scene References")
	TArray<AFinalProjectCharacter*> EncounterEnemies;

	UPROPERTY(EditInstanceOnly, Category = "Scene References")
	AFinalProjectCharacter* PlayerCharacter;

	UPROPERTY(EditInstanceOnly, Category = "Scene References")
	AEndZone* EndZone;

	int32 AliveEnemies = 0;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UIGMenuWidget> IGMenuWidgetClass;

	UPROPERTY(VisibleAnywhere)
	UIGMenuWidget* IGMenuWidget;
};