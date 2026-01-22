// Fill out your copyright notice in the Description page of Project Settings.

#include "ShapeSpawner.h"
#include "BaseShape.h"
#include "SphereShape.h"
#include "CubeShape.h"
#include "PyramidShape.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

// Sets default values
AShapeSpawner::AShapeSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	SphereClass = ASphereShape::StaticClass();
	CubeClass = ACubeShape::StaticClass();
	PyramidClass = APyramidShape::StaticClass();
}

// Called when the game starts or when spawned
void AShapeSpawner::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorld()->GetTimerManager().SetTimer(SpawnTimer, this, &AShapeSpawner::SpawnOne, SpawnInterval, true, 0.25f);
}

void AShapeSpawner::RegisterShape(ABaseShape* Shape)
{
	if (!Shape) return;
	Shape->SetSpawner(this);
	Shapes.Add(Shape); // Shapes: TArray<TWeakObjectPtr<ABaseShape>>
	++TotalSpawned;
}

void AShapeSpawner::OnShapeAutoDespawn(ABaseShape* Shape)
{
	++TotalDestroyed;

	Shapes.RemoveAllSwap([Shape](const TWeakObjectPtr<ABaseShape>& E)
	{
		return E.Get() == Shape;
	}, false);
}

void AShapeSpawner::OnShapeDestroyed(ABaseShape* Shape)
{
	++TotalDestroyed;
	Shapes.RemoveAllSwap([Shape](const TWeakObjectPtr<ABaseShape>& E)
	{
		return E.Get() == Shape;
	}, false);
}

void AShapeSpawner::UnregisterDead()
{
	Shapes.RemoveAllSwap([](const TWeakObjectPtr<ABaseShape>& E)
	{
		return !E.IsValid();
	}, false);
}

int32 AShapeSpawner::GetAliveCount()
{
	UnregisterDead();
	return Shapes.Num();
}

void AShapeSpawner::SpawnOne()
{
	UnregisterDead();
	if (Shapes.Num() >= MaxAlive) return;

	TArray<TSubclassOf<ABaseShape>> Pool;
	if (SphereClass)  Pool.Add(SphereClass);
	if (CubeClass)    Pool.Add(CubeClass);
	if (PyramidClass) Pool.Add(PyramidClass);
	if (Pool.Num() == 0) return;

	const int32 Idx = FMath::RandRange(0, Pool.Num() - 1);
	const TSubclassOf<ABaseShape> Pick = Pool[Idx];

	const FVector O = GetActorLocation();
	const FVector SpawnLoc = O + FVector(
		FMath::FRandRange(-10.f, 10.f),
		FMath::FRandRange(-20.f, 20.f),
		450.f + FMath::FRandRange(0.f, 40.f));
	const FRotator SpawnRot = FRotator::ZeroRotator;

	FActorSpawnParameters P;
	P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	if (ABaseShape* NewShape = GetWorld()->SpawnActor<ABaseShape>(Pick, SpawnLoc, SpawnRot, P))
	{
		RegisterShape(NewShape);
	}
}

// Called every frame
void AShapeSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

