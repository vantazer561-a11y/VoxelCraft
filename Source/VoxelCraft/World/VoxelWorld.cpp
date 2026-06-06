#include "World/VoxelWorld.h"
#include "World/VoxelChunk.h"
#include "Save/VoxelSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "AI/VoxelCritter.h"
AVoxelWorld::AVoxelWorld(){ PrimaryActorTick.bCanEverTick = true; }
void AVoxelWorld::BeginPlay(){ Super::BeginPlay(); if(!ChunkClass) ChunkClass=AVoxelChunk::StaticClass(); PlayerActor=UGameplayStatics::GetPlayerPawn(GetWorld(),0); LoadWorld(); UpdateStreaming(); SpawnCritters(); }
void AVoxelWorld::Tick(float D){ Super::Tick(D); Acc+=D; if(Acc>.25f){Acc=0; UpdateStreaming();} }
FIntPoint AVoxelWorld::WorldBlockToChunk(const FIntVector& B) const { return FIntPoint(FMath::FloorToInt((float)B.X/AVoxelChunk::SizeX), FMath::FloorToInt((float)B.Y/AVoxelChunk::SizeY)); }
AVoxelChunk* AVoxelWorld::GetChunk(int32 X,int32 Y) const { if(AVoxelChunk* const* C=Chunks.Find(FIntPoint(X,Y))) return *C; return nullptr; }
EBlockType AVoxelWorld::GetBlock(const FIntVector& B) const
{
    if(B.Z<0||B.Z>=AVoxelChunk::SizeZ) return EBlockType::Air; if(const EBlockType* M=ModifiedBlocks.Find(B)) return *M; FIntPoint C=WorldBlockToChunk(B); AVoxelChunk* Ch=GetChunk(C.X,C.Y); if(!Ch) return EBlockType::Air; FIntVector L=Ch->WorldBlockToLocal(B); return Ch->GetLocalBlock(L.X,L.Y,L.Z);
}
bool AVoxelWorld::SetBlock(const FIntVector& B,EBlockType T,bool Rec)
{
    if(B.Z<0||B.Z>=AVoxelChunk::SizeZ) return false; FIntPoint C=WorldBlockToChunk(B); AVoxelChunk* Ch=GetChunk(C.X,C.Y); if(!Ch) Ch=SpawnChunk(C.X,C.Y); if(!Ch) return false; FIntVector L=Ch->WorldBlockToLocal(B); bool Ok=Ch->SetLocalBlock(L.X,L.Y,L.Z,T,Rec); if(Ok&&Rec) ModifiedBlocks.Add(B,T); return Ok;
}
void AVoxelWorld::UpdateStreaming()
{
    if(!PlayerActor) PlayerActor=UGameplayStatics::GetPlayerPawn(GetWorld(),0); if(!PlayerActor) return; FVector P=PlayerActor->GetActorLocation(); FIntVector PB(FMath::FloorToInt(P.X/AVoxelChunk::BlockSize),FMath::FloorToInt(P.Y/AVoxelChunk::BlockSize),0); FIntPoint Center=WorldBlockToChunk(PB);
    for(int32 X=Center.X-RenderDistance;X<=Center.X+RenderDistance;++X) for(int32 Y=Center.Y-RenderDistance;Y<=Center.Y+RenderDistance;++Y) SpawnChunk(X,Y);
    TArray<FIntPoint> R; for(auto& K:Chunks) if(FMath::Abs(K.Key.X-Center.X)>RenderDistance+1||FMath::Abs(K.Key.Y-Center.Y)>RenderDistance+1) R.Add(K.Key); for(FIntPoint K:R){ if(AVoxelChunk* C=Chunks.FindRef(K)) C->Destroy(); Chunks.Remove(K); }
}
AVoxelChunk* AVoxelWorld::SpawnChunk(int32 X,int32 Y)
{
    FIntPoint K(X,Y); if(AVoxelChunk** E=Chunks.Find(K)) return *E; FVector L(X*AVoxelChunk::SizeX*AVoxelChunk::BlockSize,Y*AVoxelChunk::SizeY*AVoxelChunk::BlockSize,0); AVoxelChunk* C=GetWorld()->SpawnActor<AVoxelChunk>(ChunkClass,L,FRotator::ZeroRotator); if(!C) return nullptr; C->Initialize(this,X,Y,WorldSeed); Chunks.Add(K,C); for(auto& M:ModifiedBlocks) if(WorldBlockToChunk(M.Key)==K){FIntVector LB=C->WorldBlockToLocal(M.Key); C->SetLocalBlock(LB.X,LB.Y,LB.Z,M.Value,false);} return C;
}
void AVoxelWorld::SaveWorld(){ UVoxelSaveGame* S=Cast<UVoxelSaveGame>(UGameplayStatics::CreateSaveGameObject(UVoxelSaveGame::StaticClass())); if(!S)return; S->Seed=WorldSeed; for(auto& M:ModifiedBlocks){FModifiedBlock B; B.Position=M.Key; B.Type=M.Value; S->Blocks.Add(B);} UGameplayStatics::SaveGameToSlot(S,UVoxelSaveGame::SlotName(ActiveSaveSlot),0); }
void AVoxelWorld::LoadWorld(){ ModifiedBlocks.Empty(); if(!UGameplayStatics::DoesSaveGameExist(UVoxelSaveGame::SlotName(ActiveSaveSlot),0))return; UVoxelSaveGame* S=Cast<UVoxelSaveGame>(UGameplayStatics::LoadGameFromSlot(UVoxelSaveGame::SlotName(ActiveSaveSlot),0)); if(!S)return; WorldSeed=S->Seed; for(auto& B:S->Blocks) ModifiedBlocks.Add(B.Position,B.Type); }

void AVoxelWorld::SetActiveSaveSlot(int32 Slot){ SaveWorld(); ActiveSaveSlot=FMath::Max(0,Slot); ModifiedBlocks.Empty(); LoadWorld(); }
void AVoxelWorld::SpawnCritters(){ for(int32 I=0; I<8; ++I){ FVector L(FMath::RandRange(-2500,2500),FMath::RandRange(-2500,2500),4200); GetWorld()->SpawnActor<AVoxelCritter>(AVoxelCritter::StaticClass(),L,FRotator::ZeroRotator); } }



