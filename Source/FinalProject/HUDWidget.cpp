// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDWidget.h"

void UHUDWidget::SetHealthBarPercent(float NewPercent)
{
	if (NewPercent >= 0 && NewPercent <= 1)
	{
		HealthBar->SetPercent(NewPercent);
	}
}

void UHUDWidget::SetAmmoText(int32 CurrentAmmo, int32 MaxAmmoCount, int32 CurrentGrenades, int32 MaxGrenades)
{
	if (IsValid(AmmoText))
	{
		const FString Formatted = FString::Printf(
			TEXT("Ammo: %d / %d  |  Grenades: %d / %d"),
			CurrentAmmo,
			MaxAmmoCount,
			CurrentGrenades,
			MaxGrenades
		);
		AmmoText->SetText(FText::FromString(Formatted));
	}
}
