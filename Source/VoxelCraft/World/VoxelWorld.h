#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Blocks/BlockType.h"
#include "VoxelWorld.generated.h"
class AVoxelChunk;
UCLASS() class VOXELCRAFT_API AVoxelWorld : public AActor
{
    GENERATED_BODY()
public:
    AVoxelWorld();
    UPROPERTY(EditAnywhere, BlueprintReadWrite) TSubclassOf<AVoxelChunk> ChunkClass;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 RenderDistance = 4;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 WorldSeed = 1337;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 ActiveSaveSlot = 0;
    UFUNCTION(BlueprintCallable) EBlockType GetBlock(const FIntVector& WorldBlock) const;
    UFUNCTION(BlueprintCallable) bool SetBlock(const FIntVector& WorldBlock, EBlockType Type, bool bRecord = true);
    UFUNCTION(BlueprintCallable) void SaveWorld(); UFUNCTION(BlueprintCallable) void LoadWorld(); UFUNCTION(BlueprintCallable) void SetActiveSaveSlot(int32 Slot);
    FIntPoint WorldBlockToChunk(const FIntVector& B) const;
protected:
    virtual void BeginPlay() override; virtual void Tick(float DeltaSeconds) override;
private:
    UPROPERTY() AActor* PlayerActor = nullptr; UPROPERTY() TMap<FIntPoint, AVoxelChunk*> Chunks; TMap<FIntVector, EBlockType> ModifiedBlocks; float Acc = 0;
    void UpdateStreaming(); AVoxelChunk* SpawnChunk(int32 X, int32 Y); AVoxelChunk* GetChunk(int32 X, int32 Y) const; void SpawnCritters();
};
