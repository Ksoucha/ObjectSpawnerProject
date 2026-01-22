// Fill out your copyright notice in the Description page of Project Settings.

#include "CubeShape.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ACubeShape::ACubeShape()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (MeshAsset.Succeeded() && Mesh)
	{
		Mesh->SetStaticMesh(MeshAsset.Object);
	}
}

// Called when the game starts or when spawned
void ACubeShape::BeginPlay()
{
	Super::BeginPlay();
	SetRandomColor();
}

// Called every frame
void ACubeShape::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

