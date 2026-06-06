#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralMeshComponent.h"
#include "Blocks/BlockType.h"
#include "VoxelChunk.generated.h"
class AVoxelWorld;

UCLASS()
class VOXELCRAFT_API AVoxelChunk : public AActor
{
    GENERATED_BODY()
public:
    AVoxelChunk();
    static constexpr int32 SizeX = 16, SizeY = 16, SizeZ = 80;
    static constexpr float BlockSize = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) UProceduralMeshComponent* Mesh;
    int32 ChunkX = 0, ChunkY = 0;
    void Initialize(AVoxelWorld* InWorld, int32 InX, int32 InY, int32 InSeed);
    void GenerateTerrain();
    void BuildMesh();
    EBlockType GetLocalBlock(int32 X, int32 Y, int32 Z) const;
    bool SetLocalBlock(int32 X, int32 Y, int32 Z, EBlockType Type, bool bDirty = true);
    FIntVector WorldBlockToLocal(const FIntVector& W) const { return FIntVector(W.X - ChunkX * SizeX, W.Y - ChunkY * SizeY, W.Z); }
    FIntVector LocalToWorldBlock(int32 X, int32 Y, int32 Z) const { return FIntVector(ChunkX * SizeX + X, ChunkY * SizeY + Y, Z); }
private:
    UPROPERTY() AVoxelWorld* OwnerWorld = nullptr;
    UPROPERTY() TArray<EBlockType> Blocks;
    int32 Seed = 1337;
    int32 Idx(int32 X, int32 Y, int32 Z) const { return X + SizeX * (Y + SizeY * Z); }
    bool Inside(int32 X, int32 Y, int32 Z) const { return X >= 0 && X < SizeX && Y >= 0 && Y < SizeY && Z >= 0 && Z < SizeZ; }
    EBlockType Neighbor(int32 X, int32 Y, int32 Z) const;
    bool RenderFace(EBlockType A, EBlockType B) const;
    void Face(TArray<FVector>& V, TArray<int32>& T, TArray<FVector>& N, TArray<FVector2D>& UV, TArray<FColor>& C, const FVector& B, int32 F, EBlockType Type);
};
