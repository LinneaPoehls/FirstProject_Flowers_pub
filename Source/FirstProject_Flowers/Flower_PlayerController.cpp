// Fill out your copyright notice in the Description page of Project Settings.


#include "Flower_PlayerController.h"
#include "Blueprint/UserWidget.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

// Called when the game starts or when spawned
void AFlower_PlayerController::BeginPlay()
{
	Super::BeginPlay();

    UUserWidget* IntroScreen = CreateWidget(this, IntroScreenClass);
    if(IntroScreen)
    {
        IntroScreen->AddToViewport();
    }

    FTimerHandle IntroTimerHandle;
	FTimerDelegate IntroTimerDelegate = FTimerDelegate::CreateUObject(
		IntroScreen,
		&UUserWidget::RemoveFromParent
		);

	GetWorldTimerManager().SetTimer(IntroTimerHandle, IntroTimerDelegate, IntroDelay, false);

    HUD = CreateWidget(this, HUDClass);
    if(HUD)
    {
        HUD->AddToViewport();
    }

	InteractFlower = CreateWidget(this, InteractFlowerClass);
}

//============================================================================================
// MANAGE INPUT
//============================================================================================

void AFlower_PlayerController::SetPlayerEnabledState(bool bPlayerEnabled)
{
    if(bPlayerEnabled)
    {
        GetPawn()->EnableInput(this);
    }
    else
    {
        GetPawn()->DisableInput(this);
    }
}

//============================================================================================
// HUD
//============================================================================================

void AFlower_PlayerController::InteractFlowerScreen()
{
    
    if(InteractFlower)
    {
        InteractFlower->AddToViewport();            
    }
}

void AFlower_PlayerController::RemoveFlowerScreen()
{
    if(InteractFlower)
    {
        InteractFlower->RemoveFromParent();
    }
}

//============================================================================================
// END GAME
//============================================================================================

void AFlower_PlayerController::GameHasEnded(class AActor* EndGameFocus, bool bIsWinner)
{
   Super::GameHasEnded(EndGameFocus, bIsWinner);

    HUD->RemoveFromParent();
    GetPawn()->DisableInput(this);
    if(bIsWinner)
    {
        UUserWidget* WinScreen = CreateWidget(this, WinScreenClass);
        if(WinScreen)
        {
            WinScreen->AddToViewport();
        }
        UGameplayStatics::SpawnSoundAtLocation(this, WinSound, GetPawn()->GetActorLocation());
    }
    else
    {
        UUserWidget* LoseScreen = CreateWidget(this, LoseScreenClass);
        if(LoseScreen)
        {
            LoseScreen->AddToViewport();
        }
        UGameplayStatics::SpawnSoundAtLocation(this, LoseSound, GetPawn()->GetActorLocation());
    }
    GetWorldTimerManager().SetTimer(RestartTimer, this, &APlayerController::RestartLevel, RestartDelay);
}
