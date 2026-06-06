# VoxelCraft

Unreal Engine 5.5 voxel sandbox MVP for iOS. The project is prepared for unsigned IPA builds through GitHub Actions on a self-hosted macOS runner.

## Implemented gameplay

- Procedural chunked voxel terrain.
- Blocks: grass, dirt, stone, sand, wood, leaves, water, planks, brick.
- Tree generation.
- First person controller.
- Mobile HUD generated in C++ with buttons for break, place, jump, next, previous and crafting.
- Inventory with item counts.
- Crafting recipes: wood to planks, stone to brick.
- Unique simple mob actor: `VoxelCritter`.
- Runtime chunk streaming and far chunk unloading.
- Multiple save slots through `ActiveSaveSlot` on `VoxelWorld`.
- Modified block save and load.
- Vertex color block rendering data. Run `Scripts/CreateVertexColorMaterial.py` in Unreal Python to create `/Game/Materials/M_VertexColor`, then assign it to chunk meshes or a VoxelChunk Blueprint.
- GitHub Actions unsigned IPA workflow.

## Required setup

1. Open `VoxelCraft.uproject` in Unreal Engine 5.5.
2. Create `Content/Maps/Main.umap`.
3. Add one `VoxelWorld` actor to the map.
4. Add `PlayerStart` at about `Z=5000`.
5. Optional: run `Scripts/CreateVertexColorMaterial.py` from Unreal Python and assign the material.
6. Press Play.

## Controls

- WASD, move
- Mouse, look
- Space, jump
- Left mouse, break block
- Right mouse, place block
- E, next block
- Q, previous block
- 1, craft planks
- 2, craft brick

## Unsigned IPA in GitHub Actions

The workflow is `.github/workflows/ios-unsigned.yml`.

It requires a self-hosted macOS runner with labels:

```yaml
[self-hosted, macOS, unreal]
```

It expects Unreal Engine 5.5 at:

```bash
/Users/build/UnrealEngine/UE_5.5
```

Change `UE_ROOT` in the workflow if your path is different.

Unsigned IPA is a CI artifact only. It cannot be installed on a normal iPhone or submitted to TestFlight without Apple signing.

## Legal

This is an original voxel sandbox foundation. Do not use Minecraft name, textures, mobs, UI, sounds, logo or marketing.
