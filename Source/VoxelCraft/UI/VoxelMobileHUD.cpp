#include "UI/VoxelMobileHUD.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Player/VoxelPlayerCharacter.h"

void UVoxelMobileHUD::NativeConstruct()
{
    Super::NativeConstruct();
    UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("MobileRoot"));
    WidgetTree->RootWidget = Root;
    FScriptDelegate D;
    D.BindUFunction(this, TEXT("OnBreak")); AddButton(Root, TEXT("Break"), FVector2D(1120,520), FVector2D(170,80), D);
    D.BindUFunction(this, TEXT("OnPlace")); AddButton(Root, TEXT("Place"), FVector2D(920,520), FVector2D(170,80), D);
    D.BindUFunction(this, TEXT("OnNext")); AddButton(Root, TEXT("Next"), FVector2D(1050,420), FVector2D(150,70), D);
    D.BindUFunction(this, TEXT("OnPrev")); AddButton(Root, TEXT("Prev"), FVector2D(870,420), FVector2D(150,70), D);
    D.BindUFunction(this, TEXT("OnJump")); AddButton(Root, TEXT("Jump"), FVector2D(1120,320), FVector2D(160,80), D);
    D.BindUFunction(this, TEXT("OnCraftPlanks")); AddButton(Root, TEXT("Wood>Planks"), FVector2D(30,360), FVector2D(210,70), D);
    D.BindUFunction(this, TEXT("OnCraftBrick")); AddButton(Root, TEXT("Stone>Brick"), FVector2D(30,450), FVector2D(210,70), D);
}
void UVoxelMobileHUD::AddButton(UCanvasPanel* Root, const FString& Label, const FVector2D& Pos, const FVector2D& Size, FScriptDelegate Delegate)
{
    UButton* B = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass()); UTextBlock* T = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass()); T->SetText(FText::FromString(Label)); B->AddChild(T); B->OnClicked.Add(Delegate); UCanvasPanelSlot* S = Root->AddChildToCanvas(B); S->SetPosition(Pos); S->SetSize(Size);
}
static AVoxelPlayerCharacter* P(UVoxelMobileHUD* W){ return Cast<AVoxelPlayerCharacter>(W->GetOwningPlayerPawn()); }
void UVoxelMobileHUD::OnBreak(){ if(auto* C=P(this)) C->BreakBlock(); } void UVoxelMobileHUD::OnPlace(){ if(auto* C=P(this)) C->PlaceBlock(); } void UVoxelMobileHUD::OnNext(){ if(auto* C=P(this)) C->SelectNextBlock(); } void UVoxelMobileHUD::OnPrev(){ if(auto* C=P(this)) C->SelectPreviousBlock(); } void UVoxelMobileHUD::OnJump(){ if(auto* C=P(this)) C->Jump(); } void UVoxelMobileHUD::OnCraftPlanks(){ if(auto* C=P(this)) C->CraftPlanks(); } void UVoxelMobileHUD::OnCraftBrick(){ if(auto* C=P(this)) C->CraftBrick(); }
