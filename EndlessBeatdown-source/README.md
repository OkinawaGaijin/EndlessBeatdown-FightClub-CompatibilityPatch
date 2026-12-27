# Endless Beatdown

A melee mod for GTA VI on PC (story mode, game version 1.0.2.1).

Throw somebody to the ground and keep punching for as long as you want. No more getting up after a few hits, and nobody you grab breaks free. Knives and machetes work the same way, even on bodies that are already on the ground.

- Endless punching and stabbing
- Victims can't kick you off or escape
- Up to 5 punches they live, from 6 on they're dead when you get up
- No new keys, works with controller and keyboard
- Settings in the .ini or live in the [Kerosene](https://github.com/ACDevkit/Kerosene) menu (optional)

## Installation

You need [VISE](https://github.com/letilav0/VISE) or [ViceHook](https://github.com/0x000NULL/vicehook). Get the ZIP from **Releases** and use only the folder for your loader, never both.

1. Close the game.
2. Copy `EndlessBeatdown.asi` and `EndlessBeatdown.ini` into your loader's folder:
   - VISE: `plugins`, next to `vise_core.dll`
   - ViceHook: `mods`, where `ViceHook.dll` is
3. Start the game.

To uninstall, delete both files.

## Building

You need Python and the Zig compiler: `pip install ziglang==0.17.1`

For VISE:

```
python -m ziglang c++ -target x86_64-windows-gnu -std=c++20 -O2 -shared -s -DENDLESS_BEATDOWN_VISE -Ivise-sdk src/plugin.cpp -o EndlessBeatdown.dll
```

For ViceHook:

```
python -m ziglang c++ -target x86_64-windows-gnu -std=c++20 -O2 -shared -s -DENDLESS_BEATDOWN_VICEHOOK -Ivise-sdk src/plugin.cpp -o EndlessBeatdown.dll
```

Rename `EndlessBeatdown.dll` to `EndlessBeatdown.asi`. Always set exactly one of the two `ENDLESS_BEATDOWN_` options.

| Path | What it is |
| --- | --- |
| `src/plugin.cpp` | the mod |
| `src/platform.hpp` | Windows helpers: settings file, keys, memory reads |
| `src/kerosene_addon.h` | Kerosene add-on interface |
| `vise-sdk/` | headers of the VISE SDK 1.0.1 |

## Credits

Uses parts of the VISE SDK and the Kerosene add-on interface, both under the MIT License. See [THIRD-PARTY-LICENSES.txt](THIRD-PARTY-LICENSES.txt).

This is an unofficial fan mod. It is not made or supported by Rockstar Games or Take-Two Interactive.
