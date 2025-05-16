#!/usr/bin/env bash

# Usage: ./extract_lines_from_log.sh logfile.log

if [ $# -ne 1 ]; then
  echo "Usage: $0 <logfile>"
  exit 1
fi

LOGFILE="$1"

# List of all the “value” indices from your mapping
values=(
  14 15 16 17 18 19 20 21 22 23
  25 26 27 28 29 30 31 32 33 34
  36 37 38 39 40 41 42 43 44 45
  47
  86 97 108 119
)

for v in "${values[@]}"; do
  # compute target line numbers
  l1=$(( 867 + v * 10 ))   # line number where to start looking from 
  l2=$(( 872 + v * 10 ))

  echo "=== value=$v  →  line $l1 ==="
  sed -n "${l1}p" "$LOGFILE"
  echo

  echo "=== value=$v  →  line $l2 ==="
  sed -n "${l2}p" "$LOGFILE"
  echo
done

