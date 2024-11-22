#!/bin/bash

# File containing the list of numbers
input_file="non_matching_HITS_numbers.txt" #"non_matching_numbers.txt"
output_file="unique_HITS_numbers.txt"

# Remove duplicate lines and save the unique numbers to a new file
sort -u "$input_file" > "$output_file"

echo "Unique numbers have been written to $output_file."

