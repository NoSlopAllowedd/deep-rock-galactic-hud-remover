# (UI) HUD Remover

A client-side visual mod for the standard Deep Rock Galactic game. It lets players hide selected HUD elements with dynamic settings.
Lets you put hundreds/thousands of hours in DRG without killing your OLED monitor!

## Features

- Configure the crosshair idle delay (5 seconds by default).
- Toggle mission HUD elements: player icons, Bosco, mutators and warnings, objectives, compass/depth, oxygen, and ammo.
- Keep health, shield, perks, ammo, or grenades visible independently.
- Show objectives and resources dynamically.
- Configure Space Rig HUD elements separately.
- Temporarily show this ALL HUD elements while the laser pointer is active.

The mod changes HUD visibility only. It does not effect gameplay or performance.

## Requirements

- [Mod Hub](https://mod.io/g/drg/m/mod-hub#description) 

## Install

- Install through the [Deep Rock Galactic mod.io page](https://mod.io/g/drg](https://mod.io/g/drg/m/hudremover#description).
- For manual install using [karl](https://github.com/p8086/karl) is reccomended (works with atomic linux distros) and drag `OLEDHUDRemover_P.pak` into it.

## Build from source

The project is built in a Linux Distrobox. Building requires CMake, a C++17 compiler, Clang 20, Python 3 with PyYAML, Rust/Cargo, and the matching Deep Rock Galactic SDK, AssetGen, and repak.

Clone the build dependencies into `.build-tools/`:

```sh
git clone https://github.com/Elytras/DRG-Blueprint-Cpp-SDK.git .build-tools/drg-sdk
git clone https://github.com/Elytras/CPP-to-blueprint-compiler.git .build-tools/assetgen
git clone https://github.com/trumank/repak.git .build-tools/repak-src
```

Build AssetGen and repak, then compile and package the mod:

```sh
cmake -S .build-tools/assetgen -B .build-tools/assetgen-build -DCMAKE_BUILD_TYPE=Release
cmake --build .build-tools/assetgen-build --parallel

CARGO_HOME="$PWD/.build-tools/cargo-home" \
CARGO_TARGET_DIR="$PWD/.build-tools/repak-target" \
cargo build --release --locked --no-default-features \
  --manifest-path .build-tools/repak-src/Cargo.toml -p repak_cli

PATH="$PWD/.build-tools/repak-target/release:$PATH" \
python3 .build-tools/assetgen/tools/bpbuild.py . \
  .build-tools/drg-sdk/UeApi .build-tools/assetgen-build/assetgen --force

zip -j out/OLEDHUDRemover_0.1.17.zip out/OLEDHUDRemover_P.pak
```

See the [AssetGen guide](https://github.com/Elytras/CPP-to-blueprint-compiler/blob/main/GUIDE.md) for toolchain details. The build tools and generated files are excluded from this repository.

## Verification

The mod is intended to be visual-only. Verified classification is assigned by mod.io/Deep Rock Galactic reviewers

ROCK AND STONE!
