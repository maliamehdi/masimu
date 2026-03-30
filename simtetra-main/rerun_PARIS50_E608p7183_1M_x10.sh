#!/usr/bin/env bash
set -euo pipefail

# Re-run PARIS50 response at 608.7183 keV
# - 10 repetitions
# - 1,000,000 events each
# - output files: resp_PARIS50_E608p7183keV_repN.root (N=1..10)
#
# Intended usage: run FROM the output directory where you want the .root files.
# Example:
#   cd /srv/data/Geant4/FROZEN-Malia/response_matrix_scan_centre_20260311
#   /srv/data/Geant4/FROZEN-Malia/rerun_PARIS50_E608p7183_1M_x10.sh

PARIS_NAME="50"
ENERGY_KEV="608.7183"
EVENTS_DEFAULT=1000000
REPS_DEFAULT=10
NTHREADS_DEFAULT=36

EVENTS="${EVENTS:-${EVENTS_DEFAULT}}"
REPS="${REPS:-${REPS_DEFAULT}}"
NTHREADS="${NTHREADS:-${NTHREADS_DEFAULT}}"

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
RESULTS_DIR_ABS="$(pwd)"

# Allow override if you want to run from a different repo/build.
PROJECT_DIR_ABS="${PROJECT_DIR:-}"

find_project_dir() {
  local d
  for d in "${SCRIPT_DIR}" "${SCRIPT_DIR}/.." "${SCRIPT_DIR}/../.." "${SCRIPT_DIR}/../../.."; do
    if [[ -f "${d}/CMakeLists.txt" ]]; then
      (cd "${d}" && pwd)
      return 0
    fi
  done
  return 1
}

if [[ -z "${PROJECT_DIR_ABS}" ]]; then
  if ! PROJECT_DIR_ABS="$(find_project_dir)"; then
    echo "[ERROR] Could not locate project directory from ${SCRIPT_DIR}." >&2
    echo "        Set PROJECT_DIR=/path/to/FROZEN-Malia and retry." >&2
    exit 1
  fi
else
  PROJECT_DIR_ABS="$(cd "${PROJECT_DIR_ABS}" && pwd)"
fi

EXE=""
if [[ -x "${PROJECT_DIR_ABS}/build/simTetra" ]]; then
  EXE="${PROJECT_DIR_ABS}/build/simTetra"
elif [[ -x "${PROJECT_DIR_ABS}/simTetra" ]]; then
  EXE="${PROJECT_DIR_ABS}/simTetra"
fi

if [[ -z "${EXE}" ]]; then
  echo "[ERROR] simTetra executable not found." >&2
  echo "        Tried: ${PROJECT_DIR_ABS}/build/simTetra and ${PROJECT_DIR_ABS}/simTetra" >&2
  exit 1
fi

ANA_DIR="${PROJECT_DIR_ABS}/myanalyse"
ENERGY_TAG="${ENERGY_KEV//./p}"
BASE_TAG="resp_PARIS${PARIS_NAME}_E${ENERGY_TAG}keV"

echo "[INFO] Project: ${PROJECT_DIR_ABS}"
echo "[INFO] Executable: ${EXE}"
echo "[INFO] Results dir (cwd): ${RESULTS_DIR_ABS}"
echo "[INFO] PARIS${PARIS_NAME}  E=${ENERGY_KEV} keV  EVENTS=${EVENTS}  REPS=${REPS}  NTHREADS=${NTHREADS}"

# Simple seed base: seconds since epoch. Override with BASE_SEED if desired.
BASE_SEED="${BASE_SEED:-$(date +%s)}"

for rep in $(seq 1 "${REPS}"); do
  tag="${BASE_TAG}_rep${rep}"
  dst_file="${RESULTS_DIR_ABS}/${tag}.root"
  log_file="${RESULTS_DIR_ABS}/log_${tag}.txt"
  macro_file="${RESULTS_DIR_ABS}/temp_${tag}.mac"

  if [[ -f "${dst_file}" ]]; then
    echo "[SKIP] ${dst_file} already exists"
    continue
  fi

  # Two-integer seed (works with RanecuEngine); also emit setSeed for compatibility.
  seed1=$((BASE_SEED + rep * 2 + 1))
  seed2=$((BASE_SEED + rep * 2 + 2))

  cat > "${macro_file}" << EOF
# ${tag}
/control/verbose 0
/run/verbose 0
/event/verbose 0
/tracking/verbose 0
/vis/disable

# Random seed (rep=${rep})
/random/setSeeds ${seed1} ${seed2}
/random/setSeed ${seed1}

/run/numberOfThreads ${NTHREADS}
/run/initialize
/gun/particle gamma
/gun/energy ${ENERGY_KEV} keV
/gun/position 0 0 0 mm
/run/beamOn ${EVENTS}
EOF

  echo "[INFO] Running ${tag} (seeds: ${seed1}, ${seed2})"

  # Run from PROJECT_DIR so RunAction writes to ./myanalyse/...
  ( cd "${PROJECT_DIR_ABS}" && TAG="${tag}" PARIS_ID="PARIS${PARIS_NAME}" "${EXE}" "${macro_file}" ) > "${log_file}" 2>&1 || {
    echo "[ERROR] Simulation failed for ${tag}. See ${log_file}" >&2
    rm -f "${macro_file}" || true
    exit 1
  }

  # Collect output file (new behavior writes under myanalyse/PARISxx/)
  src_primary="${ANA_DIR}/PARIS${PARIS_NAME}/output_${tag}.root"
  src_legacy="${ANA_DIR}/output_${tag}.root"
  src_misc="${ANA_DIR}/misc/output_${tag}.root"
  src_found=""

  if [[ -f "${src_primary}" ]]; then
    src_found="${src_primary}"
  elif [[ -f "${src_legacy}" ]]; then
    src_found="${src_legacy}"
  elif [[ -f "${src_misc}" ]]; then
    src_found="${src_misc}"
  else
    src_found=$(find "${ANA_DIR}" -name "output_${tag}.root" -type f 2>/dev/null | head -1 || true)
  fi

  if [[ -n "${src_found}" && -f "${src_found}" ]]; then
    mv -f "${src_found}" "${dst_file}"
    echo "[OK] ${dst_file}"
  else
    echo "[WARN] Output file not found for ${tag}" >&2
    echo "       Looked for: ${src_primary}" >&2
    echo "       Looked for: ${src_legacy}" >&2
    echo "       Looked for: ${src_misc}" >&2
    echo "       Check log: ${log_file}" >&2
  fi

  rm -f "${macro_file}" || true
done

echo "[DONE] Finished ${REPS} repetitions for ${BASE_TAG}"
