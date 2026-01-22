// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseShape.generated.h"

class UStaticMeshComponent;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class AShapeSpawner;

UCLASS()
class PROJETFINAL_KSENIYA_API ABaseShape : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseShape();

	FORCEINLINE void SetSpawner(AShapeSpawner* InSpawner) { OwnerSpawner = InSpawner; }

	void SetRandomColor();
	void ReactToSound(float NormalizedAmplitude);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* Mesh = nullptr;

	UPROPERTY()
	UMaterialInstanceDynamic* DynMaterial = nullptr;

	UPROPERTY()
	UMaterialInterface* FallbackMaterial = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName ColorParamName = "Color";

	UPROPERTY()
	FLinearColor CollisionFlashColor = FLinearColor::Red;

	UPROPERTY()
	bool bCollisionFlashActive = false;

	FTimerHandle CollisionFlashTimer;
	FTimerHandle SelfDestructTimer;

	UFUNCTION()
	void SelfDestruct();

	UPROPERTY(EditAnywhere, Category = "Despawn")
	float DespawnImpulseThreshold = 200000.f;

	UPROPERTY()
	AShapeSpawner* OwnerSpawner = nullptr;

	void EnsureMID();
	void SetColor(const FLinearColor& Color);
	void ReactToCollision(AActor* OtherActor, const FHitResult& Hit, const FVector& NormalImpulse);

	UFUNCTION()
	void EndCollisionFlash();

	UFUNCTION()
	void OnMeshHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
