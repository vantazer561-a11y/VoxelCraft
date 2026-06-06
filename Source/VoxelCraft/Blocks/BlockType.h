#pragma once
#include "CoreMinimal.h"
#include "BlockType.generated.h"

UENUM(BlueprintType)
enum class EBlockType : uint8 { Air, Grass, Dirt, Stone, Sand, Wood, Leaves, Water, Planks, Brick };

struct FBlockLibrary
{
    static FORCEINLINE bool IsSolid(EBlockType T) { return T != EBlockType::Air && T != EBlockType::Water; }
    static FORCEINLINE bool IsTransparent(EBlockType T) { return T == EBlockType::Air || T == EBlockType::Water || T == EBlockType::Leaves; }
    static FORCEINLINE int32 MaxSelectableBlock(){ return 9; }
    static FORCEINLINE FColor Color(EBlockType T)
    {
        switch (T) { case EBlockType::Grass: return FColor(75,170,55); case EBlockType::Dirt: return FColor(120,75,38); case EBlockType::Stone: return FColor(115,115,120); case EBlockType::Sand: return FColor(220,205,125); case EBlockType::Wood: return FColor(110,70,35); case EBlockType::Leaves: return FColor(45,135,55,210); case EBlockType::Water: return FColor(35,95,210,160); case EBlockType::Planks: return FColor(175,125,65); case EBlockType::Brick: return FColor(150,55,45); default: return FColor::Transparent; }
    }
    static FORCEINLINE FString Name(EBlockType T)
    {
        switch (T) { case EBlockType::Grass: return TEXT("Grass"); case EBlockType::Dirt: return TEXT("Dirt"); case EBlockType::Stone: return TEXT("Stone"); case EBlockType::Sand: return TEXT("Sand"); case EBlockType::Wood: return TEXT("Wood"); case EBlockType::Leaves: return TEXT("Leaves"); case EBlockType::Water: return TEXT("Water"); case EBlockType::Planks: return TEXT("Planks"); case EBlockType::Brick: return TEXT("Brick"); default: return TEXT("Air"); }
    }
};
