#!/bin/bash

# File paths
strings_file="non_matching_HITS_numbers.txt"
input_file="matched_lines_HITS.txt"
temp_file="temp_matched_lines_HITS.txt"

# Create a temporary file to store lines that do not match
cp "$input_file" "$temp_file"

# Loop through each string in strings_file and delete matching lines from input_file
while read -r string; do
  sed -i "/$string/d" "$temp_file"
done < "$strings_file"

# Move the temporary file to replace the original input file
mv "$temp_file" "$input_file"

echo "Matching lines have been removed from $input_file."

