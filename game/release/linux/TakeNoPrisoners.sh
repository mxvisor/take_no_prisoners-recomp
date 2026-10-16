#!/bin/sh
# Take No Prisoners portable launcher

cd "`dirname "$0"`"

export LD_LIBRARY_PATH="`pwd`"

exec ./take-no-prisoners "$@"
