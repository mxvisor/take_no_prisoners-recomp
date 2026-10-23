#!/usr/bin/env bash
# Run the ORIGINAL Take No Prisoners under Wine (the reference for the port).
# Options, environment and the layout of the data: SR-SDK/tools/run_orig_common.sh (--help).
set -euo pipefail
GAME_REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$GAME_REPO/SR-SDK/tools/run_orig_common.sh"

ENVP=TNP
DATA_DEFAULT="$GAME_REPO/build/disc"     # the disc with tnp.z unpacked (game/portable.cfg)
CD_DEFAULT="$GAME_REPO/../iso/iso_unpacked"      # D: = the unpacked disc (CDDATA)
WIN_EXE=tnp.exe

[ -f "$GAME_REPO/build/disc/$WIN_EXE" ] || (cd "$GAME_REPO" && python3 -I SR-SDK/tools/disc_tree.py build/disc)

run_orig_wine "$@"
