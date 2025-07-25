#!/bin/bash

# Directory to analyze
target_path="/data/atlastop4/TOPQ-2018-24"  #   /eos/atlas/atlascerngroupdisk/phys-top/toproperties/TOPQ-2018-24/full_run2_v12"

# Output file in current working directory
output_file="$(pwd)/folder_report.txt"
> "$output_file"  # Clear previous content

# Check if directory exists
if [ ! -d "$target_path" ]; then
    echo "Directory does not exist: $target_path"
    exit 1
fi

# Traverse subdirectories up to depth 4 and count files
find "$target_path" -mindepth 1 -maxdepth 4 -type d | while read -r dir; do
    file_count=$(find "$dir" -type f | wc -l)
    echo -e "$dir\t$file_count files" >> "$output_file"
done

echo "Report written to $output_file"
