// Copyright Epic Games, Inc. All Rights Reserved.

#include "FirstProject_FlowersGameMode.h"
#include "Flower_PlayerController.h"
#include "UObject/ConstructorHelpers.h"
#include "DarkFlower.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "VineWall.h"
#include "Mover.h"
#include "FinishPoint.h"

AFirstProject_FlowersGameMode::AFirstProject_FlowersGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

void AFirstProject_FlowersGameMode::BeginPlay()
{
	Super::BeginPlay();

	HandleGameStart();
}

void AFirstProject_FlowersGameMode::HandleGameStart()
{
	for(ADarkFlower* DarkFlower : TActorRange<ADarkFlower>(GetWorld()))
	{
		FlowerCount++;
	}

	Controller = Cast<AFlower_PlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	if(Controller)
	{
		Controller->GetPawn()->DisableInput(Controller);
	}

	FTimerHandle PlayerEnableTimerHandle;
	FTimerDelegate PlayerEnableTimerDelegate = FTimerDelegate::CreateUObject(
		Controller,
		&AFlower_PlayerController::SetPlayerEnabledState,
		true
		);

	GetWorldTimerManager().SetTimer(PlayerEnableTimerHandle, PlayerEnableTimerDelegate, StartDelay, false);
}

//============================================================================================
// FLOWERS
//============================================================================================

int AFirstProject_FlowersGameMode::GetFlowerCount() const
{
	return FlowerCount;
}

void AFirstProject_FlowersGameMode::SetFlowerCount(int NewFlowerCount)
{
	FlowerCount = NewFlowerCount;
}

void AFirstProject_FlowersGameMode::CheckFlowers()
{
	for(ADarkFlower* DarkFlower : TActorRange<ADarkFlower>(GetWorld()))
	{
		if(!DarkFlower->GetBDisabled())
		{
			return;
		}
	}

	TArray<AActor*> Walls;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AVineWall::StaticClass(), Walls);
	
	for(AActor* Wall : Walls)
	{
		UMover* Mover = Cast<UMover>(Wall->GetComponentByClass(MoverClass));
		if(Mover)
		{
			Mover->SetShouldMove(false);

			UGameplayStatics::SpawnSoundAtLocation(this, MoveSound, Mover->GetOwner()->GetActorLocation());
		}
	}
	
	if (FinishPointClass)
	{
    	AFinishPoint* SpawnedClass = GetWorld()->SpawnActor<AFinishPoint>(FinishPointClass, FinishPointLocation, FRotator::ZeroRotator);

		if(Controller)
		{
			UGameplayStatics::SpawnSoundAtLocation(this, FinishSpawnSound, Controller->GetPawn()->GetActorLocation());
		}
	}
}

//============================================================================================
// END GAME
//============================================================================================

void AFirstProject_FlowersGameMode::EndGame(bool bIsPlayerWinner)
{
	for(ADarkFlower* DarkFlower : TActorRange<ADarkFlower>(GetWorld()))
	{
		DarkFlower->SetBDisabled(true);
	}

	if(Controller)
	{
		Controller->GameHasEnded(Controller->GetPawn(), bIsPlayerWinner);
	}
}
