#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "VoxelPlayerController.generated.h"
UCLASS() class VOXELCRAFT_API AVoxelPlayerController : public APlayerController
{
    GENERATED_BODY()
protected:
    virtual void BeginPlay() override;
};
