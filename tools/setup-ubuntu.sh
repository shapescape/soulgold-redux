#!/usr/bin/env bash
set -euo pipefail

# Run inside Ubuntu/WSL after completing the first-launch user setup.
if [[ ! -f /etc/os-release ]]; then
    echo 'Run this script inside Ubuntu (WSL on Windows).' >&2
    exit 1
fi
. /etc/os-release
if [[ "$ID" != ubuntu ]]; then
    echo 'This setup script supports Ubuntu; see INSTALL.md for other systems.' >&2
    exit 1
fi

sudo apt-get update
sudo apt-get install -y --no-install-recommends \
    build-essential binutils-arm-none-eabi gcc-arm-none-eabi \
    libnewlib-arm-none-eabi libpng-dev python3 git ca-certificates

printf '\nInstalled build tools:\n'
arm-none-eabi-gcc --version
make --version
python3 --version
printf '\nNext: make -j"$(nproc)" -O all, then make -j"$(nproc)" check TESTS="Magikarp sale"\n'
