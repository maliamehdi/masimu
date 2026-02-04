#!/usr/bin/env bash
set -euo pipefail

SIMU_DIR="/srv/data/Geant4/masimu-1/simtetra-main/simu/build"
ANA_DIR="/srv/data/Geant4/masimu-1/simtetra-main/myanalyse/PARIS235"
RUN_CMD="./run_paris.scr"

FILES_TO_SAVE=(
  "output_PARIS235_E12490.5106keV.root"
)

# usage:
#   ./run_complement_PARIS235.sh [NLOOPS] [mode]
# mode = move (default) or copy
NLOOPS="${1:-10}"
MODE="${2:-move}"   # "move" or "copy"

die() { echo "[ERROR] $*" >&2; exit 1; }
check_file() { [[ -f "$1" ]] || die "Missing file: $ANA_DIR/$1"; }

case "$MODE" in
  move|copy) ;;
  *) die "Invalid MODE='$MODE' (use 'move' or 'copy')" ;;
esac

echo "[INFO] Will run ${NLOOPS} iterations."
echo "[INFO] Save mode: ${MODE} (move=rename, copy=duplicate)"

for ((k=1; k<=NLOOPS; k++)); do
  echo "===================================================="
  echo "[INFO] Iteration ${k}/${NLOOPS}"

  # 1) Run simulation
  cd "$SIMU_DIR"
  echo "[INFO] Running: $RUN_CMD"
  $RUN_CMD

  # 2) Save outputs with iteration suffix
  cd "$ANA_DIR"

  # check regenerated files exist
  for f in "${FILES_TO_SAVE[@]}"; do
    check_file "$f"
  done

  # iteration label: it001, it002, ...
  it=$(printf "it%03d" "$k")

  for f in "${FILES_TO_SAVE[@]}"; do
    base="${f%.root}"
    out="${base}_${it}.root"

    # safety: do not overwrite
    [[ ! -f "$out" ]] || die "Output already exists: $ANA_DIR/$out"

    if [[ "$MODE" == "move" ]]; then
      mv -v -- "$f" "$out"
    else
      cp -v -- "$f" "$out"
    fi
  done

  echo "[INFO] Saved iteration ${k} outputs in: $ANA_DIR (suffix: ${it})"
done

echo "===================================================="
echo "[INFO] All done."