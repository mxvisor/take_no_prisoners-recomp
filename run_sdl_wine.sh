#!/usr/bin/env bash
# Run the Windows build of the port of Take No Prisoners under Wine.
# Options, environment and the layout of the data: SR-SDK/tools/run_common.sh (--help).
set -euo pipefail
GAME_REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$GAME_REPO/SR-SDK/tools/run_common.sh"

PROG=take-no-prisoners
ENVP=TNP
DATA_DEFAULT="$GAME_REPO/../program_files"
DATA_MARKER=TNP.VPK
WINE_NAME=take-no-prisoners-wine
source "$GAME_REPO/tools/run_prepare.sh"

run_wine "$@"
