// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IGMenuWidget.h"
#include "EndZone.generated.h"

UCLASS()
class FINALPROJECT_API AEndZone : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEndZone();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

	UFUNCTION(BlueprintCallable)
	void FinishLevel();

	void SetLocked(bool state);

	bool isLocked = true;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UIGMenuWidget> IGMenuWidgetClass;

	UPROPERTY(VisibleAnywhere)
	UIGMenuWidget* IGMenuWidget;
};
