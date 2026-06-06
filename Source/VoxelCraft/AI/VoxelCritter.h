#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoxelCritter.generated.h"
class UStaticMeshComponent;
UCLASS() class VOXELCRAFT_API AVoxelCritter : public AActor
{
    GENERATED_BODY()
public:
    AVoxelCritter();
    virtual void Tick(float DeltaSeconds) override;
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY() UStaticMeshComponent* Body;
    FVector Target;
    void PickTarget();
};
