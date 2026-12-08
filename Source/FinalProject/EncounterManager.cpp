// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterManager.h"
#include "Kismet/GameplayStatics.h"
#include "ShooterAI.h"

AEncounterManager::AEncounterManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AEncounterManager::BeginPlay()
{
	Super::BeginPlay();

	// 1. Find enemies if not manually assigned in the editor
	if (EncounterEnemies.Num() == 0)
	{
		TArray<AActor*> FoundCharacters;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AFinalProjectCharacter::StaticClass(), FoundCharacters);

		for (AActor* Actor : FoundCharacters)
		{
			AFinalProjectCharacter* Character = Cast<AFinalProjectCharacter>(Actor);
			if (!IsValid(Character) || !Character->IsAlive)
			{
				continue;
			}

			// Filter out the player so only AI-controlled characters are added
			const bool bIsAI = Cast<AShooterAI>(Character->GetController()) != nullptr
				|| Character->AutoPossessAI != EAutoPossessAI::Disabled;

			if (bIsAI)
			{
				EncounterEnemies.Add(Character);
			}
		}
	}

	// 2. Find EndZone if not manually assigned in the editor
	if (!IsValid(EndZone))
	{
		EndZone = Cast<AEndZone>(UGameplayStatics::GetActorOfClass(GetWorld(), AEndZone::StaticClass()));
	}

	AliveEnemies = 0;

	for (AFinalProjectCharacter* Enemy : EncounterEnemies)
	{
		if (IsValid(Enemy) && Enemy->IsAlive)
		{
			Enemy->OnEnemyDied.AddDynamic(this, &AEncounterManager::HandleEnemyDied);
			++AliveEnemies;
		}
	}

	if (!IsValid(PlayerCharacter))
	{
		PlayerCharacter = Cast<AFinalProjectCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	}

	if (IsValid(PlayerCharacter) && PlayerCharacter->IsAlive)
	{
		PlayerCharacter->OnPlayerDied.AddDynamic(this, &AEncounterManager::HandlePlayerDied);
	}

	UE_LOG(LogTemp, Display, TEXT("EncounterManager '%s' tracking %d enemies"), *GetActorNameOrLabel(), AliveEnemies);
}

void AEncounterManager::HandlePlayerDied()
{
	if (IsValid(PlayerCharacter))
	{
		PlayerCharacter->OnPlayerDied.RemoveDynamic(this, &AEncounterManager::HandlePlayerDied);
	}

	UE_LOG(LogTemp, Display, TEXT("Player died during encounter '%s'"), *GetActorNameOrLabel());
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	IGMenuWidget = CreateWidget<UIGMenuWidget>(UGameplayStatics::GetPlayerController(PlayerController, 0), IGMenuWidgetClass);
	if (IGMenuWidget)
	{
		IGMenuWidget->AddToViewport();

		if (PlayerController)
		{
			FInputModeUIOnly InputMode;
			PlayerController->SetInputMode(InputMode);
			PlayerController->SetShowMouseCursor(true);
		}
	}
}


void AEncounterManager::HandleEnemyDied(AFinalProjectCharacter* DeadEnemy)
{
	if (!IsValid(DeadEnemy))
	{
		return;
	}

	// Unbind so this enemy can never double-fire into this manager
	DeadEnemy->OnEnemyDied.RemoveDynamic(this, &AEncounterManager::HandleEnemyDied);

	AliveEnemies = FMath::Max(0, AliveEnemies - 1);

	UE_LOG(LogTemp, Display, TEXT("Enemy '%s' died. Remaining: %d"), *DeadEnemy->GetActorNameOrLabel(), AliveEnemies);

	if (AliveEnemies == 0)
	{
		EndZone->SetLocked(false);
	}
}