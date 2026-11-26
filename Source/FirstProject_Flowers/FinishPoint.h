// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FinishPoint.generated.h"

UCLASS()
class FIRSTPROJECT_FLOWERS_API AFinishPoint : public AActor
{
	GENERATED_BODY()
	
public:	
// FUNCTIONS
	AFinishPoint();

	virtual void Tick(float DeltaTime) override;

protected:
// FUNCTIONS
	virtual void BeginPlay() override;

};
