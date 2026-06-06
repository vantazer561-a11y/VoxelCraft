#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Blocks/BlockType.h"
#include "VoxelPlayerCharacter.generated.h"
class UCameraComponent; class AVoxelWorld; class UVoxelInventoryComponent;
UCLASS() class VOXELCRAFT_API AVoxelPlayerCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AVoxelPlayerCharacter();
    UPROPERTY(VisibleAnywhere) UCameraComponent* Camera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) UVoxelInventoryComponent* Inventory;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) EBlockType SelectedBlock = EBlockType::Dirt;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float InteractionDistance = 650.f;
    UFUNCTION(BlueprintCallable) void BreakBlock(); UFUNCTION(BlueprintCallable) void PlaceBlock(); UFUNCTION(BlueprintCallable) void SelectNextBlock(); UFUNCTION(BlueprintCallable) void SelectPreviousBlock(); UFUNCTION(BlueprintCallable) void CraftPlanks(); UFUNCTION(BlueprintCallable) void CraftBrick();
protected:
    virtual void BeginPlay() override; virtual void SetupPlayerInputComponent(UInputComponent* IC) override;
private:
    UPROPERTY() AVoxelWorld* World = nullptr;
    void MoveForward(float V); void MoveRight(float V); void Turn(float V); void LookUp(float V); bool Trace(FHitResult& H) const; FIntVector HitBlock(const FHitResult& H, bool Adj) const; void PrintSelected() const;
};
