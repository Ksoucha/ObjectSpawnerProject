// Fill out your copyright notice in the Description page of Project Settings.

#include "ReactiveGameModeBase.h"

#if __has_include("ReactivePlayerController.h")
#include "ReactivePlayerController.h"
#define HAVE_PC 1
#else
#define HAVE_PC 0
#endif

#if __has_include("ReactiveHUD.h")
#include "ReactiveHUD.h"
#define HAVE_HUD 1
#else
#define HAVE_HUD 0
#endif

AReactiveGameModeBase::AReactiveGameModeBase()
{
    #if HAVE_PC
        PlayerControllerClass = AReactivePlayerController::StaticClass();
    #endif

    #if HAVE_HUD
        HUDClass = AReactiveHUD::StaticClass();
    #endif
}
