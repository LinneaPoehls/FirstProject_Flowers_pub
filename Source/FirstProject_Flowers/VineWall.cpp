// Fill out your copyright notice in the Description page of Project Settings.


#include "VineWall.h"
#include "Mover.h"

// Sets default values
AVineWall::AVineWall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MoverComp = CreateDefaultSubobject<UMover>(TEXT("Mover"));
}

// Called when the game starts or when spawned
void AVineWall::BeginPlay()
{
	Super::BeginPlay();	
}

// Called every frame
void AVineWall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

