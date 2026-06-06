#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Blocks/BlockType.h"
#include "VoxelSaveGame.generated.h"

USTRUCT(BlueprintType)
struct FModifiedBlock
{
    GENERATED_BODY()

    UPROPERTY()
    FIntVector Position = FIntVector::ZeroValue;

    UPROPERTY()
    EBlockType Type = EBlockType::Air;
};

UCLASS()
class VOXELCRAFT_API UVoxelSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY()
    int32 Seed = 1337;

    UPROPERTY()
    TArray<FModifiedBlock> Blocks;

    static FString SlotName(int32 Slot)
    {
        return FString::Printf(TEXT("VoxelWorldSlot%d"), Slot);
    }
};
