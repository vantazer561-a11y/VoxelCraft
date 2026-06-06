#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VoxelMobileHUD.generated.h"
class UTextBlock;
UCLASS()
class VOXELCRAFT_API UVoxelMobileHUD : public UUserWidget
{
    GENERATED_BODY()
public:
    virtual void NativeConstruct() override;
    UFUNCTION() void OnBreak(); UFUNCTION() void OnPlace(); UFUNCTION() void OnNext(); UFUNCTION() void OnPrev(); UFUNCTION() void OnJump(); UFUNCTION() void OnCraftPlanks(); UFUNCTION() void OnCraftBrick();
private:
    void AddButton(class UCanvasPanel* Root, const FString& Label, const FVector2D& Pos, const FVector2D& Size, FScriptDelegate Delegate);
};
