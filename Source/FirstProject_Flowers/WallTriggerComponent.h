// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TriggerComponent.h"
#include "WallTriggerComponent.generated.h"

/**
 * 
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIRSTPROJECT_FLOWERS_API UWallTriggerComponent : public UTriggerComponent
{
	GENERATED_BODY()

protected:
// FUNCTIONS
	virtual void BeginPlay() override;

	virtual void Triggered() override;

private:
// VARIABLES & PROPERTIES
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UMover> MoverClass;

};
