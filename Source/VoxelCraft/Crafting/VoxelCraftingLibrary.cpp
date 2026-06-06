#include "Crafting/VoxelCraftingLibrary.h"
#include "Inventory/VoxelInventoryComponent.h"
bool UVoxelCraftingLibrary::CraftPlanks(UVoxelInventoryComponent* I){ if(!I || !I->ConsumeBlock(EBlockType::Wood,1)) return false; I->AddBlock(EBlockType::Planks,4); return true; }
bool UVoxelCraftingLibrary::CraftBrick(UVoxelInventoryComponent* I){ if(!I || !I->ConsumeBlock(EBlockType::Stone,4)) return false; I->AddBlock(EBlockType::Brick,1); return true; }
