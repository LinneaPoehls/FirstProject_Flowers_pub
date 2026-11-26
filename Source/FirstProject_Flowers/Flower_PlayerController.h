// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Flower_PlayerController.generated.h"

/**
 * 
 */
UCLASS()
class FIRSTPROJECT_FLOWERS_API AFlower_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
// FUNCTIONS
	void InteractFlowerScreen();
	void RemoveFlowerScreen();

	void SetPlayerEnabledState(bool bPlayerEnabled);

	virtual void GameHasEnded(class AActor* EndGameFocus, bool bIsWinner) override;

protected:
// FUNCTIONS
	virtual void BeginPlay() override;	

private:
// VARIABLES & PROPERTIES
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> IntroScreenClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> HUDClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> InteractFlowerClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> LoseScreenClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> WinScreenClass;

	UPROPERTY()
	UUserWidget* HUD;
	UPROPERTY()
	UUserWidget* InteractFlower;	

	float IntroDelay = 5.f;
	
	float RestartDelay = 10;
	FTimerHandle RestartTimer;

	UPROPERTY(EditAnywhere, Category = "Sound")
	class USoundBase* BackgroundSound;
	UPROPERTY(EditAnywhere, Category = "Sound")
	class USoundBase* WinSound;
	UPROPERTY(EditAnywhere, Category = "Sound")
	class USoundBase* LoseSound;
};

