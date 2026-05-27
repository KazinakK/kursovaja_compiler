#!/usr/bin/env bash
set -euo pipefail

sudo apt update
sudo apt install -y \
  build-essential \
  cmake \
  flex \
  bison \
  clang \
  llvm \
  file \
  gcc-mipsel-linux-gnu \
  binutils-mipsel-linux-gnu \
  qemu-user

echo "Installed build, parser, LLVM, MIPS cross-linker and QEMU packages."
