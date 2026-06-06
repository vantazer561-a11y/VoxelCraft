#pragma once
#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Blocks/BlockType.h"
#include "VoxelCraftingLibrary.generated.h"
class UVoxelInventoryComponent;

UCLASS()
class VOXELCRAFT_API UVoxelCraftingLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable) static bool CraftPlanks(UVoxelInventoryComponent* Inventory);
    UFUNCTION(BlueprintCallable) static bool CraftBrick(UVoxelInventoryComponent* Inventory);
};
