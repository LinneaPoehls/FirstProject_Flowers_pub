// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerComponent.h"
#include "Kismet/GameplayStatics.h"
#include "FirstProject_FlowersCharacter.h"

UTriggerComponent::UTriggerComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

// Called when the game starts
void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();

    Player = Cast<AFirstProject_FlowersCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));   
}

void UTriggerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if(!bTriggered)
    {
        CheckTriggerCondition();
    }
}

void UTriggerComponent::CheckTriggerCondition()
{
    TArray<AActor*> Actors;
    GetOverlappingActors(Actors, PlayerClass);
    
    for (AActor* Actor : Actors)
    {
        if (Actor == Player)
        {
           Triggered();
        }        
    }
}

void UTriggerComponent::Triggered()
{
  
}