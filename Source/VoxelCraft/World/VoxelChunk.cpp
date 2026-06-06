#include "World/VoxelChunk.h"
#include "World/VoxelWorld.h"

AVoxelChunk::AVoxelChunk()
{
    PrimaryActorTick.bCanEverTick = false;
    Mesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("ChunkMesh"));
    RootComponent = Mesh;
    Mesh->bUseAsyncCooking = true;
    Blocks.SetNum(SizeX * SizeY * SizeZ);
}

void AVoxelChunk::Initialize(AVoxelWorld* InWorld, int32 InX, int32 InY, int32 InSeed)
{
    OwnerWorld = InWorld; ChunkX = InX; ChunkY = InY; Seed = InSeed; GenerateTerrain(); BuildMesh();
}

EBlockType AVoxelChunk::GetLocalBlock(int32 X, int32 Y, int32 Z) const
{
    return Inside(X,Y,Z) ? Blocks[Idx(X,Y,Z)] : EBlockType::Air;
}

bool AVoxelChunk::SetLocalBlock(int32 X, int32 Y, int32 Z, EBlockType Type, bool)
{
    if (!Inside(X,Y,Z)) return false;
    Blocks[Idx(X,Y,Z)] = Type;
    BuildMesh();
    return true;
}

void AVoxelChunk::GenerateTerrain()
{
    for (int32 X=0; X<SizeX; ++X) for (int32 Y=0; Y<SizeY; ++Y)
    {
        float WX = ChunkX * SizeX + X, WY = ChunkY * SizeY + Y;
        float HN = FMath::PerlinNoise2D(FVector2D(WX + Seed, WY - Seed) * .025f);
        float DN = FMath::PerlinNoise2D(FVector2D(WX - Seed, WY + Seed) * .09f);
        int32 H = FMath::Clamp(28 + FMath::RoundToInt(HN * 18.f + DN * 4.f), 6, SizeZ - 4);
        int32 WL = 24;
        for (int32 Z=0; Z<SizeZ; ++Z)
        {
            EBlockType T = EBlockType::Air;
            if (Z < H - 5) T = EBlockType::Stone; else if (Z < H - 1) T = EBlockType::Dirt; else if (Z == H - 1) T = H <= WL + 1 ? EBlockType::Sand : EBlockType::Grass; else if (Z <= WL) T = EBlockType::Water;
            Blocks[Idx(X,Y,Z)] = T;
        }
        float TN = FMath::PerlinNoise2D(FVector2D(WX + 1234.f, WY - 567.f) * .2f);
        if (H > WL + 2 && TN > .62f && X > 2 && X < SizeX-3 && Y > 2 && Y < SizeY-3)
        {
            for (int32 T=0; T<4; ++T) if (Inside(X,Y,H+T)) Blocks[Idx(X,Y,H+T)] = EBlockType::Wood;
            for (int32 LX=-2; LX<=2; ++LX) for (int32 LY=-2; LY<=2; ++LY) for (int32 LZ=3; LZ<=5; ++LZ)
                if (FMath::Abs(LX)+FMath::Abs(LY)+FMath::Max(0,LZ-4) <= 4 && Inside(X+LX,Y+LY,H+LZ) && GetLocalBlock(X+LX,Y+LY,H+LZ)==EBlockType::Air) Blocks[Idx(X+LX,Y+LY,H+LZ)] = EBlockType::Leaves;
        }
    }
}

EBlockType AVoxelChunk::Neighbor(int32 X, int32 Y, int32 Z) const
{
    if (Inside(X,Y,Z)) return GetLocalBlock(X,Y,Z);
    return OwnerWorld ? OwnerWorld->GetBlock(LocalToWorldBlock(X,Y,Z)) : EBlockType::Air;
}

bool AVoxelChunk::RenderFace(EBlockType A, EBlockType B) const
{
    if (A == EBlockType::Air) return false;
    if (B == EBlockType::Air) return true;
    if (A == EBlockType::Water) return B != EBlockType::Water;
    return FBlockLibrary::IsTransparent(B);
}

void AVoxelChunk::Face(TArray<FVector>& V, TArray<int32>& T, TArray<FVector>& N, TArray<FVector2D>& UV, TArray<FColor>& C, const FVector& B, int32 F, EBlockType Type)
{
    int32 S0 = V.Num(); float S = BlockSize; FVector P[4], No;
    switch(F){case 0:P[0]=B+FVector(S,0,0);P[1]=B+FVector(S,S,0);P[2]=B+FVector(S,S,S);P[3]=B+FVector(S,0,S);No=FVector(1,0,0);break;case 1:P[0]=B+FVector(0,S,0);P[1]=B;P[2]=B+FVector(0,0,S);P[3]=B+FVector(0,S,S);No=FVector(-1,0,0);break;case 2:P[0]=B+FVector(0,S,0);P[1]=B+FVector(S,S,0);P[2]=B+FVector(S,S,S);P[3]=B+FVector(0,S,S);No=FVector(0,1,0);break;case 3:P[0]=B+FVector(S,0,0);P[1]=B;P[2]=B+FVector(0,0,S);P[3]=B+FVector(S,0,S);No=FVector(0,-1,0);break;case 4:P[0]=B+FVector(0,0,S);P[1]=B+FVector(S,0,S);P[2]=B+FVector(S,S,S);P[3]=B+FVector(0,S,S);No=FVector(0,0,1);break;default:P[0]=B+FVector(0,S,0);P[1]=B+FVector(S,S,0);P[2]=B+FVector(S,0,0);P[3]=B;No=FVector(0,0,-1);break;}
    for(int32 I=0; I<4; ++I){V.Add(P[I]); N.Add(No); C.Add(FBlockLibrary::Color(Type));}
    T.Append({S0,S0+1,S0+2,S0,S0+2,S0+3}); UV.Append({FVector2D(0,0),FVector2D(1,0),FVector2D(1,1),FVector2D(0,1)});
}

void AVoxelChunk::BuildMesh()
{
    TArray<FVector> V,N; TArray<int32> T; TArray<FVector2D> UV; TArray<FColor> C; TArray<FProcMeshTangent> Tan;
    for(int32 X=0;X<SizeX;++X)for(int32 Y=0;Y<SizeY;++Y)for(int32 Z=0;Z<SizeZ;++Z){EBlockType Ty=GetLocalBlock(X,Y,Z); if(Ty==EBlockType::Air) continue; FVector B(X*BlockSize,Y*BlockSize,Z*BlockSize); if(RenderFace(Ty,Neighbor(X+1,Y,Z)))Face(V,T,N,UV,C,B,0,Ty); if(RenderFace(Ty,Neighbor(X-1,Y,Z)))Face(V,T,N,UV,C,B,1,Ty); if(RenderFace(Ty,Neighbor(X,Y+1,Z)))Face(V,T,N,UV,C,B,2,Ty); if(RenderFace(Ty,Neighbor(X,Y-1,Z)))Face(V,T,N,UV,C,B,3,Ty); if(RenderFace(Ty,Neighbor(X,Y,Z+1)))Face(V,T,N,UV,C,B,4,Ty); if(RenderFace(Ty,Neighbor(X,Y,Z-1)))Face(V,T,N,UV,C,B,5,Ty);}
    Mesh->ClearAllMeshSections(); Mesh->CreateMeshSection(0,V,T,N,UV,C,Tan,true);
}
