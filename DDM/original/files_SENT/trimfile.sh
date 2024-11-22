#!/bin/bash

# Input and output file paths
input_file="ttyyDatasets.txt"
output_file="trimmed_ttyy_Datasets.txt"

# Use sed to remove trailing parts of lines after "tid*00"
sed 's/\(tid[0-9]\{8\}_00\).*/\1/' "$input_file" > "$output_file"

echo "Trailing characters after 'tid*00' have been removed and saved to $output_file."

