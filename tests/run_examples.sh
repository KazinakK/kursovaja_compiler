#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
COMPILER="${ROOT_DIR}/build/mini_mips"
OUT_DIR="${ROOT_DIR}/build/test_runs"

if [[ ! -x "${COMPILER}" ]]; then
  echo "Compiler is not built: ${COMPILER}" >&2
  echo "Run: cmake -S . -B build && cmake --build build -j" >&2
  exit 1
fi

if ! command -v clang >/dev/null 2>&1; then
  echo "clang was not found" >&2
  exit 1
fi
if ! command -v mipsel-linux-gnu-gcc >/dev/null 2>&1; then
  echo "mipsel-linux-gnu-gcc was not found" >&2
  exit 1
fi
if ! command -v qemu-mipsel >/dev/null 2>&1; then
  echo "qemu-mipsel was not found" >&2
  exit 1
fi

mkdir -p "${OUT_DIR}"

# Format: source_file input expected_output
CASES=(
  "01_arithmetic.rsx 3 11"
  "02_if_else_ternary.rsx 3 7"
  "03_for_sum.rsx 5 15"
  "04_logic.rsx 5 1"
  "05_float_cast.rsx 4 6"
  "06_functions.rsx 5 11"
  "07_nested_for_ternary.rsx 6 9"
)

for case_data in "${CASES[@]}"; do
  read -r file input expected <<<"${case_data}"
  stem="${file%.rsx}"
  src="${ROOT_DIR}/tests/examples/${file}"
  run_dir="${OUT_DIR}/${stem}"
  mkdir -p "${run_dir}"

  ir="${run_dir}/${stem}.ll"
  asm="${run_dir}/${stem}.mips.s"
  obj="${run_dir}/${stem}.mips.o"
  app="${run_dir}/${stem}.mipsel"

  log="${run_dir}/${stem}.compiler.log"

  if ! "${COMPILER}" "${src}" --ir "${ir}" --asm "${asm}" --obj "${obj}" >"${log}" 2>&1; then
    echo "FAIL ${file}: compiler error. Log:" >&2
    cat "${log}" >&2
    exit 1
  fi

  if ! mipsel-linux-gnu-gcc -static -DINPUT_VALUE="${input}" "${ROOT_DIR}/runtime/demo_main.c" "${obj}" -o "${app}" >"${run_dir}/${stem}.link.log" 2>&1; then
    echo "FAIL ${file}: linker error. Log:" >&2
    cat "${run_dir}/${stem}.link.log" >&2
    exit 1
  fi

  actual="$(qemu-mipsel "${app}" | tr -d '\r')"

  if [[ "${actual}" == "${expected}" ]]; then
    echo "PASS ${file} input=${input} -> ${actual}"
  else
    echo "FAIL ${file} input=${input}: expected ${expected}, got ${actual}" >&2
    exit 1
  fi
done

echo "ALL TESTS PASSED"
