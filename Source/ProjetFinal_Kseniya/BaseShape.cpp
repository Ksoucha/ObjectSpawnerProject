// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseShape.h"
#include "ShapeSpawner.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/CollisionProfile.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
#include "TimerManager.h"

// Sets default values
ABaseShape::ABaseShape()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	Mesh->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
	Mesh->SetSimulatePhysics(true);
	Mesh->SetNotifyRigidBodyCollision(true);
	Mesh->SetGenerateOverlapEvents(false);

	Mesh->BodyInstance.bUseCCD = true;
	Mesh->SetLinearDamping(0.1f);
	Mesh->SetAngularDamping(0.1f);

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MatAsset(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	
	if (MatAsset.Succeeded())
	{
		FallbackMaterial = MatAsset.Object;
		Mesh->SetMaterial(0, FallbackMaterial);
	}
}

// Called when the game starts or when spawned
void ABaseShape::BeginPlay()
{
	Super::BeginPlay();

	EnsureMID();
	
	SetRandomColor();

	if (Mesh)
	{
		Mesh->OnComponentHit.AddDynamic(this, &ABaseShape::OnMeshHit);
	}

	GetWorldTimerManager().SetTimer(SelfDestructTimer, this, &ABaseShape::SelfDestruct, 20.f, false);
}

void ABaseShape::EnsureMID()
{
	if (!Mesh) return;

	if (!DynMaterial)
	{
		UMaterialInterface* BaseMat = Mesh->GetMaterial(0);
		if (!BaseMat && FallbackMaterial)
		{
			Mesh->SetMaterial(0, FallbackMaterial);
			BaseMat = FallbackMaterial;
		}
		if (!BaseMat && FallbackMaterial)
		{
			BaseMat = FallbackMaterial;
		}
		if (BaseMat)
		{
			DynMaterial = UMaterialInstanceDynamic::Create(BaseMat, this);
			Mesh->SetMaterial(0, DynMaterial);
		}
	}
}

void ABaseShape::SetColor(const FLinearColor& Color)
{
	EnsureMID();

	if (DynMaterial)
	{
		DynMaterial->SetVectorParameterValue(ColorParamName, Color);
		Mesh->SetVectorParameterValueOnMaterials(ColorParamName, FVector(Color.R, Color.G, Color.B));
	}
	else if (Mesh)
	{
		Mesh->SetVectorParameterValueOnMaterials(ColorParamName, FVector(Color.R, Color.G, Color.B));
	}
}

void ABaseShape::SetRandomColor()
{
	SetColor(FLinearColor::MakeRandomColor().CopyWithNewOpacity(1.f));
}

void ABaseShape::OnMeshHit(UPrimitiveComponent* /*HitComp*/, AActor* OtherActor, UPrimitiveComponent* /*OtherComp*/, FVector NormalImpulse, const FHitResult& Hit)
{
	ReactToCollision(OtherActor, Hit, NormalImpulse);

	if (NormalImpulse.Size() >= DespawnImpulseThreshold)
	{
		if (OwnerSpawner)
		{
			OwnerSpawner->OnShapeDestroyed(this);
		}
		Destroy();
	}
}

void ABaseShape::ReactToCollision(AActor* /*OtherActor*/, const FHitResult& /*Hit*/, const FVector& /*NormalImpulse*/)
{
	EnsureMID();
	if (!DynMaterial) return;

	CollisionFlashColor = FLinearColor(1.f, 0.1f, 0.1f, 1.f);
	DynMaterial->SetVectorParameterValue(ColorParamName, CollisionFlashColor);

	bCollisionFlashActive = true;
	GetWorldTimerManager().ClearTimer(CollisionFlashTimer);
	GetWorldTimerManager().SetTimer(CollisionFlashTimer, this, &ABaseShape::EndCollisionFlash, 0.6f, false);
}

void ABaseShape::EndCollisionFlash()
{
	bCollisionFlashActive = false;
}

void ABaseShape::ReactToSound(float /*NormalizedAmplitude*/)
{

}

void ABaseShape::SelfDestruct()
{
	if (OwnerSpawner)
	{
		OwnerSpawner->OnShapeAutoDespawn(this);
	}
	Destroy();
}

// Called every frame
void ABaseShape::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

