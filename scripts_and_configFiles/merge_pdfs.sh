# Bash script to get names of folders from "symmetrisation_file" file and then add up all the pdf's from all these foldsers recursively, compiled into a single pdf file "output_pdf" 

#!/bin/bash

# Path to the symmetrisation.txt file
symmetrisation_file="symmetrisation_nonExp.txt"

# Output PDF file name
output_pdf="merged_output_nonExp.pdf"

# Temporary file to store list of PDFs
pdf_list="pdf_list.txt"

# Create or empty the pdf_list.txt file
> "$pdf_list"

# Loop through each folder listed in symmetrisation.txt
while IFS= read -r folder; do
    # Find all PDFs in this folder recursively and add them to the list
    find "$folder" -type f -name "*.pdf" >> "$pdf_list"
done < "$symmetrisation_file"

# Merge the PDFs using pdftk
pdftk $(cat "$pdf_list") cat output "$output_pdf"

# Clean up the pdf_list.txt file
rm "$pdf_list"

echo "All PDFs have been merged into $output_pdf"

