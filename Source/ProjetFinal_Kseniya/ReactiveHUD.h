// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ReactiveHUD.generated.h"

class AShapeSpawner;

UCLASS()
class PROJETFINAL_KSENIYA_API AReactiveHUD : public AHUD
{
	GENERATED_BODY()
	
public:
	virtual void DrawHUD() override;

protected:
	UPROPERTY(EditAnywhere, Category = "UI")
	FVector2D Anchor = FVector2D(40.f, 40.f);

	UPROPERTY(EditAnywhere, Category = "UI")

	float LineH = 18.f;

	UPROPERTY(EditAnywhere, Category = "UI")
	FLinearColor TextColor = FLinearColor::White;

private:
	TWeakObjectPtr<AShapeSpawner> CachedSpawner;
};
