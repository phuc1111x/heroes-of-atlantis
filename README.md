# Heroes of Atlantis (GBA)

A loot-driven, gear-building RPG for the **Game Boy Advance**, inspired by the classic mobile MMORPG *Heroes of Atlantis* (`hofa.mobi` / `teeda.ru`).

Built with **C++20** and **[Butano](https://github.com/GValiente/butano)** on **devkitARM**, targeting:
1. **Retro Handhelds** (such as **Trimui Brick Pro** via RetroArch `mGBA` / `gpSP` cores) and real GBA hardware.
2. **Multiplayer / Online Play** via GBA **Link Cable (SIO)**, with a future WebAssembly (`mGBA-wasm`) wrapper for browser online play.

## Features (Planned & Prototype)
- **3 Hero Classes**: Warrior, Mage, Rogue — each with distinct base stats and gear affinities.
- **Gear-Building & Loot System**: Weapons, Armor, Helmets, Rings, and Amulets with Rarity tiers (Common -> Legendary) and random stat affixes (+ATK, +DEF, +HP, +CRIT, +Lifesteal).
- **Turn-Based / Tactical Dungeon Combat**: Designed for crisp D-pad + A/B/L/R controls and low-bandwidth Link Cable synchronization.
- **Link Cable Multiplayer**: 1v1 PvP Arena & 2P Co-op Dungeon architecture (`include/link_cable.h`).

## Building

### Prerequisites
- [devkitARM](https://devkitpro.org/) (`DEVKITPRO` & `DEVKITARM` environment variables set)
- [Butano](https://github.com/GValiente/butano) (default path: `/home/antigravity/butano`, override with `BUTANO_DIR=/path/to/butano`)
- `python3` and `make`

### Compile `.gba` ROM
```bash
make -j$(nproc)
```
Output: `heroes_of_atlantis.gba`

### Running on Trimui Brick Pro
Copy `heroes_of_atlantis.gba` to your SD card's `Roms/GBA/` directory and launch with **mGBA** or **gpSP** in RetroArch.

## Documentation
- [Game Design Document](docs/GDD.md)
