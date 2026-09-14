#!/bin/bash
# run_all.sh
# Run AK8Analyze (fill) then AK8Plot (draw) for multiple samples x
# multiple HLT pT thresholds.
#
# Usage:
#   ./run_all.sh              # analyze + plot (default)
#   ./run_all.sh analyze      # analyze only  (fill + save ROOT, no PDFs)
#   ./run_all.sh plot         # plot only     (re-draw from existing ROOT files)
#
# Output structure:
#   output/<sample>/pt<X>/
#     <sample>_pt<X>.root
#     plots/
#       AK8_kin_*.pdf
#       AK8Match_*.pdf

set -e  # exit on error

MODE="${1:-all}"   # all | analyze | plot

ANALYZE_BIN="./AK8Analyze"
PLOT_BIN="./AK8Plot"

# Samples to process: "<label>:<filelist>"
SAMPLES=(
    "ZtoTT:input/ZtoTTSample_v3.list"
    "QCD:input/QCDSample_v3.list"
    "TTbar:input/TTbarSample_v3.list"
)

# pT thresholds to scan
# 400 added for the boosted-top study (p_T>15 GeV is too soft for a top
# mass peak; 200 is a first check, 400 is where it should actually show up)
PT_CUTS=(15 100 150 200 300 400)

# Check binaries
if [[ "${MODE}" == "all" || "${MODE}" == "analyze" ]] && [ ! -f "${ANALYZE_BIN}" ]; then
    echo "Error: ${ANALYZE_BIN} not found. Run 'make' first."
    exit 1
fi
if [[ "${MODE}" == "all" || "${MODE}" == "plot" ]] && [ ! -f "${PLOT_BIN}" ]; then
    echo "Error: ${PLOT_BIN} not found. Run 'make' first."
    exit 1
fi

echo "========================================="
echo "AK8JetStudy — sample x pT scan (mode: ${MODE})"
echo "  samples : ${SAMPLES[*]}"
echo "  pT cuts : ${PT_CUTS[*]}"
echo "========================================="

for ENTRY in "${SAMPLES[@]}"; do
    SAMPLE="${ENTRY%%:*}"
    FILELIST="${ENTRY#*:}"

    if [[ "${MODE}" == "all" || "${MODE}" == "analyze" ]] && [ ! -f "${FILELIST}" ]; then
        echo "Warning: filelist not found: ${FILELIST}, skipping sample=${SAMPLE}"
        continue
    fi

    for PT in "${PT_CUTS[@]}"; do
        CONFIG="config/cut_config_pt${PT}.txt"
        OUTDIR="output/${SAMPLE}/pt${PT}"
        ROOTFILE="${OUTDIR}/${SAMPLE}_pt${PT}.root"

        if [[ "${MODE}" == "all" || "${MODE}" == "analyze" ]] && [ ! -f "${CONFIG}" ]; then
            echo "Warning: config not found: ${CONFIG}, skipping pt=${PT}"
            continue
        fi

        echo ""
        echo "-----------------------------------------"
        echo "Sample ${SAMPLE} — pT > ${PT} GeV (mode: ${MODE})"
        echo "-----------------------------------------"

        if [[ "${MODE}" == "all" || "${MODE}" == "analyze" ]]; then
            echo "  [analyze] filelist=${FILELIST} config=${CONFIG} -> ${ROOTFILE}"
            ${ANALYZE_BIN} \
                --filelist  "${FILELIST}" \
                --output    "${ROOTFILE}" \
                --selection "${CONFIG}"
        fi

        if [[ "${MODE}" == "all" || "${MODE}" == "plot" ]]; then
            if [ ! -f "${ROOTFILE}" ]; then
                echo "Warning: ${ROOTFILE} not found, skipping plot step for sample=${SAMPLE} pt=${PT}"
                continue
            fi
            echo "  [plot] ${ROOTFILE} -> ${OUTDIR}/plots/"
            ${PLOT_BIN} --input "${ROOTFILE}"
        fi

        echo "Done: sample=${SAMPLE} pt=${PT}"
    done
done

echo ""
echo "========================================="
echo "All done. Results in output/<sample>/pt<X>/"
echo "========================================="
