// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"

// Sets default values
AProjectile::AProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Projectile Mesh"));
	RootComponent = ProjectileMesh;
	
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement Component"));
	ProjectileMovementComponent->InitialSpeed = 1300.f;
	ProjectileMovementComponent->MaxSpeed = 1300.f;

}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();

	BurstComp = UNiagaraFunctionLibrary::SpawnSystemAttached(ProjectileBurst, ProjectileMesh, TEXT("Projectile Burst"), FVector(0.0f, 0.0f, 0.0f), ProjectileMesh->GetComponentRotation(), EAttachLocation::SnapToTargetIncludingScale, false);
	TrailComp = UNiagaraFunctionLibrary::SpawnSystemAttached(ProjectileTrail, ProjectileMesh, TEXT("Projectile Trail"), FVector(0.0f, 0.0f, 0.0f), ProjectileMesh->GetComponentRotation(), EAttachLocation::SnapToTargetIncludingScale, false);

	ProjectileMesh->OnComponentHit.AddDynamic(this, &AProjectile::OnHit);

	ProjectileSoundComp = UGameplayStatics::SpawnSoundAttached(ProjectileSound, ProjectileMesh);
}

// Called every frame
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	UGameplayStatics::SpawnSoundAttached(ImpactSound, ProjectileMesh);

	AActor* MyOwner = GetOwner();
	if(MyOwner == nullptr)
	{
		Destroy();
		ProjectileSoundComp->Stop();
		return;
	}

	AController* MyOwnerInstigator = MyOwner->GetInstigatorController();
	UClass* DamageTypeClass = UDamageType::StaticClass();

	if(OtherActor && OtherActor != this && OtherActor != MyOwner)
	{
		UGameplayStatics::ApplyDamage(OtherActor, Damage, MyOwnerInstigator, this, DamageTypeClass);
	}
	Destroy();
	ProjectileSoundComp->Stop();
}