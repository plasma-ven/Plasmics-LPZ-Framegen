# lpz-mihawk40

Frame generation for GTA VI on a jailbroken base PS5, using the built-in MihawkGen network with real frames capped at 40 FPS (approximately 80 FPS on screen).

> **Status:** experimental. This build compiles successfully but has not yet been tested on a console.

**Download:** [lpz-mihawk40.elf](install/payload/lpz-mihawk40.elf)  
**SHA-256:** `6b3e1cb071bb055c4aafd9109ab7c3091f5cd5efc81c76856cdc6d7c10ea9316`

## Features

| Area | Behaviour |
| --- | --- |
| Frame generation | MihawkGen, without Guard. No Lossless Scaling files required. |
| Frame rate | Real frames are limited to 40 FPS in the flip hook. |
| Resolution | 4K output at 120 Hz, with dynamic internal render scale of 40–50%. |
| Graphics | Reduced graphics settings for performance; motion blur disabled. |
| Display | SDR or HDR, selected automatically. |

## Requirements

- Base PS5 with a jailbreak and kstuff
- GTA VI PPSA38500, version 01.002.001
- A display with 120 Hz and VRR support

## Usage

1. Cold boot, run the jailbreak and load kstuff. Do not load any other FPS unlocker or frame generation payload.
2. Set the PS5 to 4K, with 120 Hz output and VRR on Automatic. Enable VRR on the display.
3. Launch `lpz-mihawk40.elf`, then start the game.
4. Cold boot again before the next session.

There is no in-game menu.

## Troubleshooting

Logs are written to `/data/lpz/`: `auto.txt`, `boot3.txt` and `mihawk.txt`. A working start includes the line `40 FPS cap:` in `mihawk.txt`.

## Building

Requires ps5-payload-sdk v0.50 and LLVM 20 or newer, with the SDK's `bin/` directory on `PATH`.

```sh
PS5_PAYLOAD_SDK=/path/to/sdk LLVM_BIN=/path/to/llvm/bin ./build_mihawk40.sh
```

## Credits and licence

Based on [gk-lzp-lsfg](https://github.com/gangouskhan/gk-lzp-lsfg) v0.9 by gangouskhan, a fork of [LPZ Framegen](https://github.com/Lilpez/LPZ-Framegen) by Lilpez. Released under the [GNU GPL v3 or later](LICENSE).
