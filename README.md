# VoxelCraft iOS Native

This version does not use Unreal Engine and does not require your own Mac runner.

It is a native iOS Swift + SceneKit voxel sandbox MVP. GitHub Actions builds an unsigned IPA on GitHub-hosted `macos-latest` using Xcode.

## Implemented

- Native iOS app in Swift.
- SceneKit voxel terrain.
- Blocks: grass, dirt, stone, sand, wood, leaves, water, planks, brick.
- Trees.
- Touch HUD.
- Camera look by swipe.
- Movement buttons.
- Break and place blocks.
- Inventory counts.
- Crafting: wood to planks, stone to brick.
- Local world save through `UserDefaults`.
- Unsigned IPA build through GitHub Actions.

## Build

Workflow:

```text
.github/workflows/ios-unsigned.yml
```

It uses:

```yaml
runs-on: macos-latest
```

No Unreal Engine is required.
No self-hosted runner is required.

## Artifact

After a successful Action run, download:

```text
VoxelCraftIOS-unsigned-ipa
```

The IPA file inside:

```text
VoxelCraftIOS-unsigned.ipa
```

## Important

Unsigned IPA is only a build artifact. Normal iPhones will not install it without signing. For real device testing you need Apple signing or a signed TestFlight build.

## Legal

This is an original voxel sandbox foundation. Do not use Minecraft name, textures, sounds, mobs, logo or UI.
