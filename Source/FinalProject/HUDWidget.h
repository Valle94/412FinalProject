// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "HUDWidget.generated.h"

UCLASS()
class FINALPROJECT_API UHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, meta = (BindWidgetOptional))
	UProgressBar* HealthBar;

	UPROPERTY(EditAnywhere, meta = (BindWidgetOptional))
	UTextBlock* AmmoText;

	void SetHealthBarPercent(float NewPercent);
	void SetAmmoText(int32 CurrentAmmo, int32 MaxAmmoCount, int32 CurrentGrenades, int32 MaxGrenades);
};
