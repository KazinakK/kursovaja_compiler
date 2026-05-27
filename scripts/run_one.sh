#!/usr/bin/env bash
set -euo pipefail

if [[ $# -lt 2 ]]; then
  echo "Usage: $0 <source.rsx> <input-int>" >&2
  exit 1
fi

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SRC="$1"
INPUT="$2"
STEM="$(basename "${SRC%.rsx}")"
OUT_DIR="${ROOT_DIR}/build/one_${STEM}"
mkdir -p "${OUT_DIR}"

"${ROOT_DIR}/build/mini_mips" "${SRC}" \
  --ir "${OUT_DIR}/${STEM}.ll" \
  --asm "${OUT_DIR}/${STEM}.mips.s" \
  --obj "${OUT_DIR}/${STEM}.mips.o" \
  --trace

file "${OUT_DIR}/${STEM}.mips.o"
mipsel-linux-gnu-nm -g "${OUT_DIR}/${STEM}.mips.o" | grep compiled_fn
mipsel-linux-gnu-gcc -static -DINPUT_VALUE="${INPUT}" "${ROOT_DIR}/runtime/demo_main.c" "${OUT_DIR}/${STEM}.mips.o" -o "${OUT_DIR}/${STEM}.mipsel"
qemu-mipsel "${OUT_DIR}/${STEM}.mipsel"
