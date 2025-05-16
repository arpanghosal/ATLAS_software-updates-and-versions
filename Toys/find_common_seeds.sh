#!/usr/bin/env bash

# For each .out file, find matching lines and prefix with filename
for f in *.out; do
  awk '/^Processed 0 toys starting with seed/ {print FILENAME": "$0}' "$f"
done > list.txt

echo "Done — see list.txt"



