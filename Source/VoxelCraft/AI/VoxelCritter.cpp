#include "AI/VoxelCritter.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"
AVoxelCritter::AVoxelCritter(){ PrimaryActorTick.bCanEverTick=true; Body=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body")); RootComponent=Body; static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube")); if(Cube.Succeeded()) Body->SetStaticMesh(Cube.Object); Body->SetWorldScale3D(FVector(.45f,.45f,.45f)); }
void AVoxelCritter::BeginPlay(){ Super::BeginPlay(); PickTarget(); }
void AVoxelCritter::PickTarget(){ Target = GetActorLocation() + FVector(FMath::RandRange(-900,900),FMath::RandRange(-900,900),0); }
void AVoxelCritter::Tick(float D){ Super::Tick(D); FVector L=GetActorLocation(); FVector Dir=(Target-L); if(Dir.SizeSquared()<40000) PickTarget(); Dir.Z=0; Dir.Normalize(); SetActorLocation(L+Dir*D*160.f, true); AddActorWorldRotation(FRotator(0,80.f*D,0)); }


