#include "Game/VoxelGameMode.h"
#include "Player/VoxelPlayerCharacter.h"
#include "Game/VoxelPlayerController.h"
AVoxelGameMode::AVoxelGameMode(){ DefaultPawnClass = AVoxelPlayerCharacter::StaticClass(); PlayerControllerClass = AVoxelPlayerController::StaticClass(); }
