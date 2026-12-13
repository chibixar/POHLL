#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

typst compile main.typ main.pdf
typst compile task-sheet.typ task-sheet.pdf

mkdir -p print
rm -f print/*.pdf
cp task-sheet.pdf print/A4_task_sheet.pdf

TOTAL_PAGES=$(pdfinfo main.pdf | awk '/^Pages:/ {print $2}')

DRAWING_PAGES=()
DRAWING_SIZES=()

while IFS= read -r line; do
  if [[ "$line" =~ ^Page[[:space:]]+([0-9]+)[[:space:]]+size:.*\((A[0-3])\) ]]; then
    DRAWING_PAGES+=("${BASH_REMATCH[1]}")
    DRAWING_SIZES+=("${BASH_REMATCH[2]}")
  fi
done < <(pdfinfo -f 1 -l "$TOTAL_PAGES" main.pdf)

if (( ${#DRAWING_PAGES[@]} != 3 )); then
  echo "Error: expected 3 large-format drawing pages (PD1, PD2, PD3), found ${#DRAWING_PAGES[@]}" >&2
  exit 1
fi

PD1_PAGE="${DRAWING_PAGES[0]}"
PD2_PAGE="${DRAWING_PAGES[1]}"
PD3_PAGE="${DRAWING_PAGES[2]}"
PD1_SIZE="${DRAWING_SIZES[0]}"
PD2_SIZE="${DRAWING_SIZES[1]}"
PD3_SIZE="${DRAWING_SIZES[2]}"

LISTING_START=$((PD3_PAGE + 1))
VEDOMOST_PAGE="$TOTAL_PAGES"
LISTING_END=$((VEDOMOST_PAGE - 1))

if (( LISTING_START % 2 != 0 )); then
  echo "Warning: Appendix G starts on odd page $LISTING_START; update binding in 05-appendices.typ to 'binding: left'." >&2
fi

# Collect all single-sided A4 pages (exclude task sheet pp. 2-3 printed duplex on 1 sheet,
# large drawings PD1-PD3, and duplex Appendix G listing)
SINGLE_RANGES=()
for ((p = 1; p <= TOTAL_PAGES; p++)); do
  if (( p == 2 || p == 3 )); then
    continue
  fi
  if [[ "$p" == "$PD1_PAGE" || "$p" == "$PD2_PAGE" || "$p" == "$PD3_PAGE" ]]; then
    continue
  fi
  if (( p >= LISTING_START && p <= LISTING_END )); then
    continue
  fi
  SINGLE_RANGES+=("$p")
done

PD1_OUT="print/${PD1_SIZE}_PD1_classes.pdf"
PD2_OUT="print/${PD2_SIZE}_PD2_sorted.pdf"
PD3_OUT="print/${PD3_SIZE}_PD3_load_all.pdf"

pdftk main.pdf cat "${SINGLE_RANGES[@]}" output print/A4_single.pdf
pdftk main.pdf cat "${LISTING_START}-${LISTING_END}" output print/A4_duplex_listing.pdf
pdftk main.pdf cat "$PD1_PAGE" output "$PD1_OUT"
pdftk main.pdf cat "$PD2_PAGE" output "$PD2_OUT"
pdftk main.pdf cat "$PD3_PAGE" output "$PD3_OUT"

echo "Generated print files in print/:"
for f in print/A4_task_sheet.pdf print/A4_single.pdf print/A4_duplex_listing.pdf "$PD1_OUT" "$PD2_OUT" "$PD3_OUT"; do
  cnt=$(pdfinfo "$f" | awk '/^Pages:/ {print $2}')
  sz=$(pdfinfo -f 1 -l 1 "$f" | awk -F'[()]' '/^Page[[:space:]]+1[[:space:]]+size:/ {print $2}')
  printf "  %-30s %3s стр. (%s)\n" "$(basename "$f")" "$cnt" "$sz"
done
