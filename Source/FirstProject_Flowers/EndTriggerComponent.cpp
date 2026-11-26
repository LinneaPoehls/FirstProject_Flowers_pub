// Fill out your copyright notice in the Description page of Project Settings.


#include "EndTriggerComponent.h"
#include "FirstProject_FlowersGameMode.h"
#include "Kismet/GameplayStatics.h"

// Called when the game starts
void UEndTriggerComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UEndTriggerComponent::Triggered()
{
    bTriggered = true;
    AFirstProject_FlowersGameMode* GameMode = Cast<AFirstProject_FlowersGameMode>(UGameplayStatics::GetGameMode(this));
    GameMode->EndGame(true);
}