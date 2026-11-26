// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VineWall.generated.h"

UCLASS()
class FIRSTPROJECT_FLOWERS_API AVineWall : public AActor
{
	GENERATED_BODY()
	
public:	
// FUNCTIONS
	AVineWall();

	virtual void Tick(float DeltaTime) override;

protected:
// FUNCTIONS
	virtual void BeginPlay() override;

private:
// VARIABLES & PROPERTIES
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class UMover* MoverComp;

};
