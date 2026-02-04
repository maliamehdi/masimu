#!/usr/bin/env bash
# Run each energy as an independent Geant4 run (one /run/beamOn per process)
# This avoids multi-run file overwrite/corruption issues.
# Usage:
#   ./run_single_energy_batch.sh PARIS50 energies.txt 5000 8
# Args:
#   PARIS_ID      e.g. PARIS50
#   ENERGY_FILE   text file with one energy value in keV per line (e.g. 50, 500, 2000)
#   EVENTS        number of events per energy (beamOn)
#   MAX_PROCS     (optional) concurrent processes (default 1)
# Env overrides:
#   G4APP=./simTetra   path to executable (default ./simTetra)
#   QUIET=1            suppress Geant4 banner
#   NTHREADS=32        Geant4 MT threads per run (default 32)
#   BASE_SEED=12345    base seed for the whole batch (default: current epoch seconds)
# Output:
#   ROOT files moved to: ../../myanalyse/<PARIS_ID>/output_<PARIS_ID>_E<energy>keV.root
#   Simple logs: logs/<PARIS_ID>_E<energy>.log (only if QUIET not set)
set -euo pipefail
PARIS_ID=${1:?Need PARIS_ID}
ENERGY_FILE=${2:?Need energy file}
EVENTS=${3:?Need events per energy}
MAX_PROCS=${4:-1}
G4APP=${G4APP:-./simTetra}
NTHREADS=${NTHREADS:-36}
BUILD_DIR=$(pwd)
LOGDIR=logs_single_energy
mkdir -p "$LOGDIR"

# ---- NEW: base seed for the whole batch (override with BASE_SEED=... in env) ----
BASE_SEED=${BASE_SEED:-$(date +%s)}

ENERGIES=()
# Detect alias-style macro line like: /control/alias Elist {5.5 13.44 ...}
if grep -qE '^[[:space:]]*/control/alias[[:space:]]+[A-Za-z_][A-Za-z0-9_]*[[:space:]]*\{.*\}' "$ENERGY_FILE"; then
  content=$(sed -n 's/.*{\(.*\)}.*/\1/p' "$ENERGY_FILE" | tr -s ' \t' ' ')
  for tok in $content; do
    if [[ $tok =~ ^[0-9]+([.][0-9]+)?$ ]]; then
      ENERGIES+=("$tok")
    fi
  done
else
  while IFS= read -r line; do
    [[ -z "$line" ]] && continue
    # strip comments
    line=${line%%#*}
    line=$(echo "$line" | tr -d ' \t')
    [[ -z "$line" ]] && continue
    # accept pure numbers only
    if [[ $line =~ ^[0-9]+([.][0-9]+)?$ ]]; then
      ENERGIES+=("$line")
    fi
  done < "$ENERGY_FILE"
fi

if (( ${#ENERGIES[@]} == 0 )); then
  echo "No energies parsed from $ENERGY_FILE" >&2
  exit 1
fi

echo "Running ${#ENERGIES[@]} energies for $PARIS_ID with $EVENTS events each (max $MAX_PROCS parallel)" >&2

# Function to run one energy
do_one() {
  local E="$1"; local PARIS_ID="$2"; local EVENTS="$3"; local APP="$4"; local LOGDIR="$5";
  local TAG="${PARIS_ID}_E${E}keV"
  local MAC="tmp_${TAG}.mac"
  local OUTDIR="../../myanalyse/${PARIS_ID}_testcut"
  mkdir -p "$OUTDIR"

  # ---- NEW: derive per-run seeds (unique across parallel processes) ----
  # Use PID + base seed + a simple numeric hash of E (keV with decimals).
  local pid="$$"
  local Ehash
  Ehash=$(echo "$E" | awk '{s=$0; gsub(/\./,"",s); if(s=="") s=0; print s%1000000}')
  local s1=$((BASE_SEED + 100000*pid + 10*Ehash + 11))
  local s2=$((BASE_SEED + 100000*pid + 10*Ehash + 97))

  # Informative start message
  if [[ -n "${QUIET:-}" ]]; then
    echo "[START][quiet] $TAG" >&2
  else
    echo "[START] $TAG -> $LOGDIR/${TAG}.log" >&2
  fi

  cat > "$MAC" <<EOF
/control/verbose 0
/run/verbose 0
/event/verbose 0
/tracking/verbose 0
/run/numberOfThreads ${NTHREADS}
/random/setSeeds ${s1} ${s2}

/run/initialize 
/gps/particle gamma
/gps/ene/type Mono
/gps/energy ${E} keV
# -------------------------
#   POSITION : disque
# -------------------------
/gps/pos/type Plane
/gps/pos/shape Circle
/gps/pos/centre 0 0 0 mm     # centre du disque
/gps/pos/radius 10 mm          # rayon du disque (à adapter)
/gps/pos/rot1 1 0 0           # axe u du plan
/gps/pos/rot2 0 1 0           # axe v du plan
# -> Ici le disque est dans le plan XY (normale +Z)

# -------------------------
#   DIRECTION : isotrope 4π
# -------------------------
/gps/ang/type iso

/run/beamOn ${EVENTS}
EOF

  local run_rc=0
  if [[ -n "${QUIET:-}" ]]; then
    PARIS_ID="$PARIS_ID" TAG="$TAG" "$APP" "$MAC" >/dev/null 2>&1 || run_rc=$?
  else
    PARIS_ID="$PARIS_ID" TAG="$TAG" "$APP" "$MAC" >"$LOGDIR/${TAG}.log" 2>&1 || run_rc=$?
  fi

  # Move output file into per-PARIS directory if present
  local SRC="../../myanalyse/output_${TAG}.root"
  if [[ -f "$SRC" ]]; then
    mv -f "$SRC" "$OUTDIR/" || true
  fi

  # Done message
  if [[ -n "${QUIET:-}" ]]; then
    if (( run_rc == 0 )); then
      echo "[DONE][quiet] $TAG" >&2
    else
      echo "[FAIL][quiet][$run_rc] $TAG" >&2
    fi
  else
    if (( run_rc == 0 )); then
      if [[ -f "$OUTDIR/output_${TAG}.root" ]]; then
        echo "[DONE] $TAG -> $OUTDIR/output_${TAG}.root" >&2
      else
        echo "[WARN] $TAG terminé sans fichier ROOT (rc=$run_rc)" >&2
      fi
    else
      echo "[FAIL][$run_rc] $TAG (voir log: $LOGDIR/${TAG}.log)" >&2
    fi
  fi

  # Enregistrer statut dans tableau global
  echo "${TAG};${run_rc}" >> run_status_${PARIS_ID}.csv
  rm -f "$MAC"
}

# Parallel dispatcher (portable, avoids 'wait -n' requirement)
echo "TAG;rc" > run_status_${PARIS_ID}.csv
for E in "${ENERGIES[@]}"; do
  # Throttle to MAX_PROCS concurrent background jobs
  while true; do
    running_jobs=$(jobs -r -p | wc -l)
    if (( running_jobs < MAX_PROCS )); then
      break
    fi
    sleep 0.2
  done
  do_one "$E" "$PARIS_ID" "$EVENTS" "$G4APP" "$LOGDIR" &
done
wait

fails=$(grep -c ';' run_status_${PARIS_ID}.csv || true)
bad=$(grep -c ';[1-9][0-9]*$' run_status_${PARIS_ID}.csv || true)
echo "All runs complete. Output files in ../../myanalyse/${PARIS_ID}/ output_${PARIS_ID}_E*.root" >&2
echo "Status summary: entries=$fails, failures=$bad (details: run_status_${PARIS_ID}.csv)" >&2