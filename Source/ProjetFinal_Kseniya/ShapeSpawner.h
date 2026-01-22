// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShapeSpawner.generated.h"

class ABaseShape;

UCLASS()
class PROJETFINAL_KSENIYA_API AShapeSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AShapeSpawner();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FORCEINLINE int32 GetAlive()
	{
		UnregisterDead();
		return Shapes.Num();
	}

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FORCEINLINE int32 GetScore() const
	{
		return 0;
	}

	UFUNCTION(BlueprintCallable, Category = "Stats")
	int32 GetAliveCount();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FORCEINLINE int32 GetTotalSpawned() const { return TotalSpawned; }

	UFUNCTION(BlueprintCallable, Category = "Stats")
	FORCEINLINE int32 GetTotalDestroyed() const { return TotalDestroyed; }

	void OnShapeAutoDespawn(ABaseShape* Shape);
	void OnShapeDestroyed(ABaseShape* Shape);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Spawn")
	float SpawnInterval = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Spawn")
	int32 MaxAlive = 30;

	UPROPERTY(EditDefaultsOnly, Category = "Classes")
	TSubclassOf<ABaseShape> SphereClass;

	UPROPERTY(EditDefaultsOnly, Category = "Classes")
	TSubclassOf<ABaseShape> CubeClass;

	UPROPERTY(EditDefaultsOnly, Category = "Classes")
	TSubclassOf<ABaseShape> PyramidClass;

	FTimerHandle SpawnTimer;

	UPROPERTY()
	TArray<TWeakObjectPtr<ABaseShape>> Shapes;

	UPROPERTY(VisibleAnywhere, Category = "Stats")
	int32 TotalSpawned = 0;

	UPROPERTY(VisibleAnywhere, Category = "Stats")
	int32 TotalDestroyed = 0;

	void SpawnOne();
	void RegisterShape(ABaseShape* Shape);
	void UnregisterDead();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
