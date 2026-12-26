# lpz-mihawk40

Fork of [gk-lzp-lsfg](https://github.com/gangouskhan/gk-lzp-lsfg) v0.9, itself a fork of
[LPZ Framegen](https://github.com/Lilpez/LPZ-Framegen) by Lilpez. GPL v3 or later (see LICENSE).

GTA VI PPSA38500 01.002.001, jailbroken base PS5. **Not yet tested on a console.**

## Changes from gk-lzp-lsfg v0.9
- Frame generator: MihawkGen (built in, no Guard) instead of Lossless Scaling. No `lossless.pack` needed.
- Real frames are limited to 40 FPS in the flip hook (about 80 FPS on screen with frame generation).
  v0.9 only set a 25 ms game timer, which real frames could exceed.

Kept: 4K output at 120 Hz, internal render scale 40-50%, lighter graphics, motion blur off,
SDR/HDR selection, one game session per cold boot. No in-game menu.

## Run
1. Cold boot, jailbreak, kstuff loaded. No other FPS unlocker or frame generation payload.
2. PS5: 120 Hz output and VRR on Automatic, 4K. VRR on in the display.
3. Launch `lpz-mihawk40.elf`, then start the game.
4. Cold reboot before the next session.

Logs: `/data/lpz/auto.txt`, `boot3.txt`, `mihawk.txt`. The last one should contain `40 FPS cap:`.

## Build
    PS5_PAYLOAD_SDK=/path/to/sdk LLVM_BIN=/path/to/llvm/bin ./build_mihawk40.sh

Needs ps5-payload-sdk v0.50 and LLVM 20 or newer, with the SDK's `bin/` on PATH.

## Download
[lpz-mihawk40.elf](install/payload/lpz-mihawk40.elf) (untested on a console)

SHA-256: `6b3e1cb071bb055c4aafd9109ab7c3091f5cd5efc81c76856cdc6d7c10ea9316`
