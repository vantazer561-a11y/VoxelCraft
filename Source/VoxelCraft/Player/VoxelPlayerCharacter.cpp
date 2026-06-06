#include "Player/VoxelPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "World/VoxelWorld.h"
#include "World/VoxelChunk.h"
#include "Inventory/VoxelInventoryComponent.h"
#include "Crafting/VoxelCraftingLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
AVoxelPlayerCharacter::AVoxelPlayerCharacter(){ Camera=CreateDefaultSubobject<UCameraComponent>(TEXT("Camera")); Camera->SetupAttachment(GetRootComponent()); Camera->SetRelativeLocation(FVector(0,0,72)); Camera->bUsePawnControlRotation=true; Inventory=CreateDefaultSubobject<UVoxelInventoryComponent>(TEXT("Inventory")); GetCharacterMovement()->MaxWalkSpeed=620; GetCharacterMovement()->JumpZVelocity=520; }
void AVoxelPlayerCharacter::BeginPlay(){ Super::BeginPlay(); World=Cast<AVoxelWorld>(UGameplayStatics::GetActorOfClass(GetWorld(),AVoxelWorld::StaticClass())); if(Inventory && Inventory->Items.Num()==0) Inventory->AddStarterItems(); }
void AVoxelPlayerCharacter::SetupPlayerInputComponent(UInputComponent* IC){ Super::SetupPlayerInputComponent(IC); IC->BindAxis("MoveForward",this,&AVoxelPlayerCharacter::MoveForward); IC->BindAxis("MoveRight",this,&AVoxelPlayerCharacter::MoveRight); IC->BindAxis("Turn",this,&AVoxelPlayerCharacter::Turn); IC->BindAxis("LookUp",this,&AVoxelPlayerCharacter::LookUp); IC->BindAction("Jump",IE_Pressed,this,&ACharacter::Jump); IC->BindAction("BreakBlock",IE_Pressed,this,&AVoxelPlayerCharacter::BreakBlock); IC->BindAction("PlaceBlock",IE_Pressed,this,&AVoxelPlayerCharacter::PlaceBlock); IC->BindAction("NextBlock",IE_Pressed,this,&AVoxelPlayerCharacter::SelectNextBlock); IC->BindAction("PreviousBlock",IE_Pressed,this,&AVoxelPlayerCharacter::SelectPreviousBlock); IC->BindAction("CraftPlanks",IE_Pressed,this,&AVoxelPlayerCharacter::CraftPlanks); IC->BindAction("CraftBrick",IE_Pressed,this,&AVoxelPlayerCharacter::CraftBrick); }
void AVoxelPlayerCharacter::MoveForward(float V){ if(V) AddMovementInput(GetActorForwardVector(),V); } void AVoxelPlayerCharacter::MoveRight(float V){ if(V) AddMovementInput(GetActorRightVector(),V); } void AVoxelPlayerCharacter::Turn(float V){ AddControllerYawInput(V); } void AVoxelPlayerCharacter::LookUp(float V){ AddControllerPitchInput(V); }
bool AVoxelPlayerCharacter::Trace(FHitResult& H) const { FVector S=Camera->GetComponentLocation(); return GetWorld()->LineTraceSingleByChannel(H,S,S+Camera->GetForwardVector()*InteractionDistance,ECC_Visibility,FCollisionQueryParams(SCENE_QUERY_STAT(VoxelTrace),false,this)); }
FIntVector AVoxelPlayerCharacter::HitBlock(const FHitResult& H,bool Adj) const { FVector P=H.ImpactPoint+H.ImpactNormal*(Adj?5.f:-5.f); return FIntVector(FMath::FloorToInt(P.X/AVoxelChunk::BlockSize),FMath::FloorToInt(P.Y/AVoxelChunk::BlockSize),FMath::FloorToInt(P.Z/AVoxelChunk::BlockSize)); }
void AVoxelPlayerCharacter::BreakBlock(){ if(!World)return; FHitResult H; if(Trace(H)){ FIntVector B=HitBlock(H,false); EBlockType T=World->GetBlock(B); if(T!=EBlockType::Air && T!=EBlockType::Water && World->SetBlock(B,EBlockType::Air,true) && Inventory) Inventory->AddBlock(T,1); } }
void AVoxelPlayerCharacter::PlaceBlock(){ if(!World || !Inventory)return; if(!Inventory->ConsumeBlock(SelectedBlock,1)){ PrintSelected(); return; } FHitResult H; if(Trace(H)) World->SetBlock(HitBlock(H,true),SelectedBlock,true); else Inventory->AddBlock(SelectedBlock,1); }
void AVoxelPlayerCharacter::SelectNextBlock(){ int32 N=(int32)SelectedBlock+1; if(N>FBlockLibrary::MaxSelectableBlock())N=1; SelectedBlock=(EBlockType)N; PrintSelected(); }
void AVoxelPlayerCharacter::SelectPreviousBlock(){ int32 N=(int32)SelectedBlock-1; if(N<1)N=FBlockLibrary::MaxSelectableBlock(); SelectedBlock=(EBlockType)N; PrintSelected(); }
void AVoxelPlayerCharacter::CraftPlanks(){ UVoxelCraftingLibrary::CraftPlanks(Inventory); PrintSelected(); }
void AVoxelPlayerCharacter::CraftBrick(){ UVoxelCraftingLibrary::CraftBrick(Inventory); PrintSelected(); }
void AVoxelPlayerCharacter::PrintSelected() const { if(GEngine) GEngine->AddOnScreenDebugMessage(-1,1.2f,FColor::White,FString::Printf(TEXT("%s x%d"),*FBlockLibrary::Name(SelectedBlock),Inventory?Inventory->GetCount(SelectedBlock):0)); }
