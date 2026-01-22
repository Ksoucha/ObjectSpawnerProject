// Fill out your copyright notice in the Description page of Project Settings.

#include "ReactiveHUD.h"
#include "ShapeSpawner.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"

void AReactiveHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!CachedSpawner.IsValid())
	{
		for (TActorIterator<AShapeSpawner> It(GetWorld()); It; ++It)
		{
			CachedSpawner = *It;
			break;
		}
	}

	if (!Canvas || !CachedSpawner.IsValid()) return;

	const int32 Alive = CachedSpawner->GetAliveCount();
	const int32 Spawned = CachedSpawner->GetTotalSpawned();
	const int32 Lost = CachedSpawner->GetTotalDestroyed();

	UFont* Font = GEngine ? GEngine->GetMediumFont() : nullptr;

	float X = Anchor.X;
	float Y = Anchor.Y;

	DrawText(FString::Printf(TEXT("Alive: %d"), Alive), TextColor, X, Y, Font);
	Y += LineH;
	DrawText(FString::Printf(TEXT("Spawned: %d"), Spawned), TextColor, X, Y, Font);
	Y += LineH;
	DrawText(FString::Printf(TEXT("Destroyed: %d"), Lost), TextColor, X, Y, Font);
}


