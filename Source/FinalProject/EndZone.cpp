// Fill out your copyright notice in the Description page of Project Settings.


#include "EndZone.h"

#include "Kismet/GameplayStatics.h"


// Sets default values
AEndZone::AEndZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AEndZone::BeginPlay()
{
	Super::BeginPlay();
	
}

void AEndZone::FinishLevel()
{
	UE_LOG(LogTemp, Display, TEXT("TRIGGERED"));
	if (isLocked == false) 
	{
		IGMenuWidget = CreateWidget<UIGMenuWidget>(UGameplayStatics::GetPlayerController(GetWorld(), 0), IGMenuWidgetClass);
		if (IGMenuWidget)
		{
			IGMenuWidget->AddToViewport();
		}

		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

		if (PlayerController)
		{
			FInputModeUIOnly InputMode;
			PlayerController->SetInputMode(InputMode);
			PlayerController->SetShowMouseCursor(true);
		}
	}
}

void AEndZone::SetLocked(bool state)
{
	isLocked = state;
}
