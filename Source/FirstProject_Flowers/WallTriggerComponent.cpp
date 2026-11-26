// Fill out your copyright notice in the Description page of Project Settings.


#include "WallTriggerComponent.h"
#include "Mover.h"

// Called when the game starts
void UWallTriggerComponent::BeginPlay()
{
	Super::BeginPlay();   
}

void UWallTriggerComponent::Triggered()
{
    bTriggered = true;
    UMover* Mover = Cast<UMover>(GetOwner()->GetComponentByClass(MoverClass));
    Mover->SetShouldMove(true);
}