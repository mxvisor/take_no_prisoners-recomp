#!/usr/bin/env bash
# Run the Windows build of the port of Take No Prisoners under Wine.
# Options, environment and the layout of the data: SR-SDK/tools/run_common.sh (--help).
set -euo pipefail
GAME_REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$GAME_REPO/SR-SDK/tools/run_common.sh"

PROG=take-no-prisoners
ENVP=TNP
DATA_DEFAULT="$GAME_REPO/build/dist/portable"     # make portable-data: the disc as game/portable.cfg installs it
DATA_MARKER=TNP.VPK
source "$GAME_REPO/tools/run_prepare.sh"

run_wine "$@"
