#include "Inventory/VoxelInventoryComponent.h"
UVoxelInventoryComponent::UVoxelInventoryComponent(){ PrimaryComponentTick.bCanEverTick = false; }
void UVoxelInventoryComponent::AddBlock(EBlockType Type, int32 Count){ if(Type==EBlockType::Air || Count<=0) return; Items.FindOrAdd(Type) += Count; }
bool UVoxelInventoryComponent::ConsumeBlock(EBlockType Type, int32 Count){ if(Type==EBlockType::Air || Count<=0) return false; int32& V = Items.FindOrAdd(Type); if(V < Count) return false; V -= Count; return true; }
int32 UVoxelInventoryComponent::GetCount(EBlockType Type) const { if(const int32* V = Items.Find(Type)) return *V; return 0; }
void UVoxelInventoryComponent::AddStarterItems(){ AddBlock(EBlockType::Dirt, 32); AddBlock(EBlockType::Stone, 16); AddBlock(EBlockType::Wood, 8); }
