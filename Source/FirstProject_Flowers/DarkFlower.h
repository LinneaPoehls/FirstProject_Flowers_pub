// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "DarkFlower.generated.h"

UCLASS()
class FIRSTPROJECT_FLOWERS_API ADarkFlower : public APawn
{
	GENERATED_BODY()

public:
// VARIABLES & PROPERTIES
	const bool GetBDisabled();

// FUNCTIONS
	ADarkFlower();

	virtual void Tick(float DeltaTime) override;

	void Disabled();
	void SetBDisabled(bool newbDisabled);

protected:
// FUNCTIONS
	virtual void BeginPlay() override;

	void Rotate(FVector LookAtTarget);
	void Fire();

private:
// VARIABLES & PROPERTIES
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class UCapsuleComponent* CapsuleComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* MeshDark;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* MeshLight;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* ProjectileSpawnPoint;
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	float RotationOffset = 40.f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<class AProjectile> ProjectileClass;

	class AFirstProject_FlowersCharacter* Player;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<class UHealthComponent> HealthCompClass;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float FireRange = 1000.f;

	FTimerHandle FireRateTimerHandle;
	float FireRate = 2.f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float HealingPower = 1.f;

	bool bDisabled = false;

	UPROPERTY(EditAnywhere, Category = "Combat")
	class UNiagaraSystem* TransformEffect;
	class UNiagaraComponent* EffectComp;
	UPROPERTY(EditAnywhere, Category = "Combat")
	class USoundBase* TransformSound;
	
// FUNCTIONS
	void CheckFireCondition();

	bool InFireRange();

};
