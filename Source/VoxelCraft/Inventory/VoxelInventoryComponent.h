#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Blocks/BlockType.h"
#include "VoxelInventoryComponent.generated.h"

UCLASS(ClassGroup=(Voxel), meta=(BlueprintSpawnableComponent))
class VOXELCRAFT_API UVoxelInventoryComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UVoxelInventoryComponent();
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TMap<EBlockType, int32> Items;
    UFUNCTION(BlueprintCallable) void AddBlock(EBlockType Type, int32 Count = 1);
    UFUNCTION(BlueprintCallable) bool ConsumeBlock(EBlockType Type, int32 Count = 1);
    UFUNCTION(BlueprintCallable) int32 GetCount(EBlockType Type) const;
    UFUNCTION(BlueprintCallable) void AddStarterItems();
};
