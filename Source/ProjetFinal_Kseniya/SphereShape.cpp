// Fill out your copyright notice in the Description page of Project Settings.

#include "SphereShape.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ASphereShape::ASphereShape()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (MeshAsset.Succeeded() && Mesh)
	{
		Mesh->SetStaticMesh(MeshAsset.Object);
	}
}

// Called when the game starts or when spawned
void ASphereShape::BeginPlay()
{
	Super::BeginPlay();
	SetRandomColor();
}

// Called every frame
void ASphereShape::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

