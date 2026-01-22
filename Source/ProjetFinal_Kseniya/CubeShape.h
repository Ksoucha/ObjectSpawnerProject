// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseShape.h"
#include "CubeShape.generated.h"

UCLASS()
class PROJETFINAL_KSENIYA_API ACubeShape : public ABaseShape
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACubeShape();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
