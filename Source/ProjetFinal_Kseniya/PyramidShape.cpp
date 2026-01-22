// Fill out your copyright notice in the Description page of Project Settings.

#include "PyramidShape.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
APyramidShape::APyramidShape()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (MeshAsset.Succeeded() && Mesh)
	{
		Mesh->SetStaticMesh(MeshAsset.Object);
	}
}

// Called when the game starts or when spawned
void APyramidShape::BeginPlay()
{
	Super::BeginPlay();
	SetRandomColor();
}

// Called every frame
void APyramidShape::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

