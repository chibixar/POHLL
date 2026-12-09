#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

typst compile main.typ main.pdf

mkdir -p print
rm -f print/*.pdf

TOTAL_PAGES=$(pdfinfo main.pdf | awk '/^Pages:/ {print $2}')

A1_PAGE=""
A2_PAGE=""
A3_PAGE=""

while IFS= read -r line; do
  if [[ "$line" =~ ^Page[[:space:]]+([0-9]+)[[:space:]]+size:.*\((A[0-4])\) ]]; then
    p="${BASH_REMATCH[1]}"
    sz="${BASH_REMATCH[2]}"
    case "$sz" in
      A1) A1_PAGE="$p" ;;
      A2) A2_PAGE="$p" ;;
      A3) A3_PAGE="$p" ;;
    esac
  fi
done < <(pdfinfo -f 1 -l "$TOTAL_PAGES" main.pdf)

if [[ -z "$A1_PAGE" || -z "$A2_PAGE" || -z "$A3_PAGE" ]]; then
  echo "Error: could not detect A1/A2/A3 pages in main.pdf" >&2
  exit 1
fi

LISTING_START=$((A3_PAGE + 1))
VEDOMOST_PAGE="$TOTAL_PAGES"
LISTING_END=$((VEDOMOST_PAGE - 1))

if (( LISTING_START % 2 != 0 )); then
  echo "Warning: Appendix G starts on odd page $LISTING_START; update binding in 05-appendices.typ to 'binding: left'." >&2
fi

# Collect all single-sided A4 pages (everything except A1, A2, A3, and duplex listing)
SINGLE_RANGES=()
for ((p = 1; p <= TOTAL_PAGES; p++)); do
  if [[ "$p" == "$A1_PAGE" || "$p" == "$A2_PAGE" || "$p" == "$A3_PAGE" ]]; then
    continue
  fi
  if (( p >= LISTING_START && p <= LISTING_END )); then
    continue
  fi
  SINGLE_RANGES+=("$p")
done

pdftk main.pdf cat "${SINGLE_RANGES[@]}" output print/A4_single.pdf
pdftk main.pdf cat "${LISTING_START}-${LISTING_END}" output print/A4_duplex_listing.pdf
pdftk main.pdf cat "$A1_PAGE" output print/A1_PD1_classes.pdf
pdftk main.pdf cat "$A2_PAGE" output print/A2_PD2_load_all.pdf
pdftk main.pdf cat "$A3_PAGE" output print/A3_PD3_remove_node.pdf

echo "Generated print files in print/:"
for f in print/A4_single.pdf print/A4_duplex_listing.pdf print/A1_PD1_classes.pdf print/A2_PD2_load_all.pdf print/A3_PD3_remove_node.pdf; do
  cnt=$(pdfinfo "$f" | awk '/^Pages:/ {print $2}')
  sz=$(pdfinfo -f 1 -l 1 "$f" | awk -F'[()]' '/^Page[[:space:]]+1[[:space:]]+size:/ {print $2}')
  printf "  %-30s %3s стр. (%s)\n" "$(basename "$f")" "$cnt" "$sz"
done
