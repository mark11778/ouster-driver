#!/bin/bash

set -e

export OPENDDS="/usr/local/OpenDDS-3.34.0"

source "$OPENDDS/setenv.sh"

rm -rf build

cmake -S . -B build \
  -DOpenDDS_DIR="$OPENDDS/cmake"

cmake --build build -j$(nproc)
