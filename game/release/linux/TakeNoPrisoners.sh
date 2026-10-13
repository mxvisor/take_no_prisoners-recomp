#!/bin/sh
# Take No Prisoners portable launcher

cd "`dirname "$0"`"

export LD_LIBRARY_PATH="`pwd`"
export TNP_CD_IMAGE="`pwd`/TNP.cue"

exec ./take-no-prisoners "$@"