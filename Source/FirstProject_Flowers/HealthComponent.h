// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIRSTPROJECT_FLOWERS_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
// FUNCTIONS
	UHealthComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	float CalculateHealthPercent() const;

	void Healing(float HealingAmount);

protected:
// FUNCTIONS
	virtual void BeginPlay() override;

private:
// VARIABLES & PROPERTIES
	UPROPERTY(EditAnywhere)
	float MaxHealth = 10.f;
	float Health = 0.f;

	class AFirstProject_FlowersGameMode* GameMode;

// FUNCTIONS
	UFUNCTION()
	void DamageTaken(AActor* DamagedActor, float Damage, const UDamageType* DamageType, class AController* Instigator, AActor* DamageCauser);

};
