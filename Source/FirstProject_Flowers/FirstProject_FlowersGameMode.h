// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FirstProject_FlowersGameMode.generated.h"

UCLASS(minimalapi)
class AFirstProject_FlowersGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
// FUNCTIONS
	AFirstProject_FlowersGameMode();
	void CheckFlowers();
	void EndGame(bool bIsPlayerWinner);

	UFUNCTION(BlueprintPure)
	int GetFlowerCount() const;
	void SetFlowerCount(int NewFlowerCount);


protected:
// FUNCTIONS
	virtual void BeginPlay() override;

private:
// VARIABLES & PROPERTIES
	int FlowerCount = 0;

	float StartDelay = 5.f;

	class AFlower_PlayerController* Controller;
	
	UPROPERTY(EditDefaultsOnly, Category = "Classes")
	TSubclassOf<class UMover> MoverClass;

	UPROPERTY(EditAnywhere, Category = "Sound")
	class USoundBase* MoveSound;

	UPROPERTY(EditDefaultsOnly, Category = "Classes")
	TSubclassOf<class AFinishPoint> FinishPointClass;

	UPROPERTY(EditAnywhere, Category = "Location")
	FVector FinishPointLocation = FVector(-6960.000000, 7880.000000, -1090.000000);

	UPROPERTY(EditAnywhere, Category = "Sound")
	class USoundBase* FinishSpawnSound;

// FUNCTIONS
	void HandleGameStart();
};



