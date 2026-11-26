// Fill out your copyright notice in the Description page of Project Settings.


#include "DarkFlower.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "FirstProject_FlowersCharacter.h"
#include "Projectile.h"
#include "TimerManager.h"
#include "NiagaraFunctionLibrary.h"
#include "HealthComponent.h"
#include "FirstProject_FlowersGameMode.h"

// Sets default values
ADarkFlower::ADarkFlower()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Collider"));
	RootComponent = CapsuleComp;

	MeshDark = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Dark"));
	MeshDark->SetupAttachment(CapsuleComp);

	MeshLight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Light"));
	MeshLight->SetupAttachment(CapsuleComp);

	//(X=0.000000,Y=0.000000,Z=-126.000000)
	//(Pitch=0.000000,Yaw=40.000000,Roll=0.000000)
	//(X=14.293223,Y=14.313223,Z=14.413223)

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(MeshDark);
}

// Called when the game starts or when spawned
void ADarkFlower::BeginPlay()
{
	Super::BeginPlay();

	MeshLight->SetVisibility(false);
	
	Player = Cast<AFirstProject_FlowersCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	//RotationOffset = MeshDark->GetComponentRotation();

	GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &ADarkFlower::CheckFireCondition, FireRate, true);
}

// Called every frame
void ADarkFlower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(InFireRange() && !bDisabled)
    {
        Rotate(Player->GetActorLocation());
    }
}

//============================================================================================
// ACTIVATE FLOWER -> Rotate and Fire
//============================================================================================

void ADarkFlower::Rotate(FVector LookAtTarget)
{
	//rotating Flower
	FVector ToTarget = LookAtTarget - MeshDark->GetComponentLocation();
	FRotator LookAtRotation = FRotator(0.f, ToTarget.Rotation().Yaw + RotationOffset, 0.f);

	MeshDark->SetWorldRotation(
		FMath::RInterpTo(
			MeshDark->GetComponentRotation(), 
			LookAtRotation, 
			UGameplayStatics::GetWorldDeltaSeconds(this), 
			25.f)
		);

	//rotating ProjectileSpawn Point
	FVector ToTargetProjectileSpawn = LookAtTarget - ProjectileSpawnPoint->GetComponentLocation();
	FRotator LookAtRotationProjectileSpawn = ToTargetProjectileSpawn.Rotation();

	ProjectileSpawnPoint->SetWorldRotation(LookAtRotationProjectileSpawn);
}

bool ADarkFlower::InFireRange()
{
    if(Player)
    {
        float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());

        if(Distance <= FireRange)
        {
            return true;
        }
    } 
    return false;
}

void ADarkFlower::CheckFireCondition()
{
	if(Player == nullptr) 
    {
        return;
    }

    if(InFireRange() && !bDisabled)
    {
        Fire();
    }
}

void ADarkFlower::Fire()
{
	FVector Location = ProjectileSpawnPoint->GetComponentLocation();
	FRotator Rotation = ProjectileSpawnPoint->GetComponentRotation();

	AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass, Location, Rotation);
	Projectile->SetOwner(this);
	//Projectile igrore Flower in collision
	UStaticMeshComponent* ProjectileMesh = Cast<UStaticMeshComponent>(Projectile->GetComponentByClass(UStaticMeshComponent::StaticClass()));
	ProjectileMesh->IgnoreActorWhenMoving(this, true);
}

//============================================================================================
// DISABLE FLOWER
//============================================================================================

void ADarkFlower::Disabled()
{
	bDisabled = true;
	MeshDark->SetVisibility(false);
	MeshLight->SetWorldRotation(MeshDark->GetComponentRotation());
	MeshLight->SetVisibility(true);

	FVector Scale(1.f, 1.f, 1.f);
	EffectComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, TransformEffect, MeshDark->GetComponentLocation(), FRotator(0.0f, 0.0f, 0.0f), Scale, true);

	UGameplayStatics::SpawnSoundAtLocation(this, TransformSound, MeshDark->GetComponentLocation());

	UHealthComponent* PlayerHealthComp = Cast<UHealthComponent>(Player->GetComponentByClass(HealthCompClass));
	PlayerHealthComp->Healing(HealingPower);

	AFirstProject_FlowersGameMode* GameMode = Cast<AFirstProject_FlowersGameMode>(UGameplayStatics::GetGameMode(this));
	GameMode->CheckFlowers();
	int NewFlowerCount = (GameMode->GetFlowerCount())-1;
	GameMode->SetFlowerCount(NewFlowerCount);
}

const bool ADarkFlower::GetBDisabled()
{
	return bDisabled;
}

void ADarkFlower::SetBDisabled(bool newbDisabled)
{
	bDisabled = newbDisabled;
}


