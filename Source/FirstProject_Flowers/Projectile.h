// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

UCLASS()
class FIRSTPROJECT_FLOWERS_API AProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
// FUNCTIONS
	AProjectile();

	virtual void Tick(float DeltaTime) override;

protected:
// FUNCTIONS
	virtual void BeginPlay() override;

private:
// VARIABLES & PROPERTIES
	UPROPERTY(EditdefaultsOnly, Category = "Combat")
	UStaticMeshComponent* ProjectileMesh;

	UPROPERTY(EditAnywhere, Category = "Combat")
	class UNiagaraSystem* ProjectileBurst;
	class UNiagaraComponent* BurstComp;

	UPROPERTY(EditAnywhere, Category = "Combat")
	class UNiagaraSystem* ProjectileTrail;
	class UNiagaraComponent* TrailComp;

	UPROPERTY(EditAnywhere, Category = "Combat")
	class USoundBase* ProjectileSound;
	class UAudioComponent* ProjectileSoundComp;

	UPROPERTY(EditAnywhere, Category = "Combat")
	class USoundBase* ImpactSound;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float Damage = 1.f;

	UPROPERTY(VisibleAnywhere, Category = "Movement")
	class UProjectileMovementComponent* ProjectileMovementComponent;

// FUNCTIONS
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

};
