export OPENDDS="/usr/local/OpenDDS-3.34.0-arm64"

rm -fr build-arm64

cmake -S . -B build-arm64 \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/arm64-toolchain.cmake" \
  -DOpenDDS_DIR="$OPENDDS/build/target/cmake" \
  -DOPENDDS_HOST_TOOLS="$OPENDDS/build/host" \
  -DOPENDDS_ACE_TAO_HOST_TOOLS="$OPENDDS/build/host/ACE_wrappers"

cmake --build build-arm64 -j1

scp -r build-arm64/ mark@mark-pi:~/drivers/ouster-driver/
