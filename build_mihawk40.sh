#!/usr/bin/env bash
# MihawkGen (no Guard), hard 40 real FPS cap, 40-50% dynamic render scale, 4K/120 Hz. No Lossless Scaling.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
export EXTRA_CFLAGS="-DLPZ_HEADLESS -DLPZ_TIMING_ONLY -DLPZ_PERF_EXTRAS -DLPZ_NO_GUARD -DGK_HDR_AUTO -DGK_FOCUS_PAUSE -DGK_FOCUS_KEEP_LAST -DGK_BOOT3_NO_FINAL_NOTIFY -DGK_EXIT_GUARD -DGK_ONE_SESSION -DGK_DRS40 -DGK_CAP40 -DGK_UI"
export LPZ_VERSION="lpz-mihawk40-v0.3"
bash "$ROOT/build.sh"
cp "$ROOT/build/lpz_framegen.elf" "$ROOT/build/lpz-mihawk40.elf"
sha256sum "$ROOT/build/lpz-mihawk40.elf"
