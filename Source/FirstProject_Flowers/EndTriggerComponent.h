// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TriggerComponent.h"
#include "EndTriggerComponent.generated.h"

/**
 * 
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIRSTPROJECT_FLOWERS_API UEndTriggerComponent : public UTriggerComponent
{
	GENERATED_BODY()

protected:
// FUNCTIONS
	virtual void BeginPlay() override;

	virtual void Triggered() override;
	
};
