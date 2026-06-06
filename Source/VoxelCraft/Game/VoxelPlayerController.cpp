#include "Game/VoxelPlayerController.h"
#include "UI/VoxelMobileHUD.h"
void AVoxelPlayerController::BeginPlay(){ Super::BeginPlay(); if(IsLocalController()){ UVoxelMobileHUD* HUD = CreateWidget<UVoxelMobileHUD>(this, UVoxelMobileHUD::StaticClass()); if(HUD) HUD->AddToViewport(); } }
