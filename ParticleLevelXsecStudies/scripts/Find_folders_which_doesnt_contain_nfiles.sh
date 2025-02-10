#!/bin/bash

# This script searches for all the sub-directories in the provided directory path and it finds out 
# the directories which doesn't contain exactly 74 files. It also prints the number of files in those 
# directories and whether they contain any file containing the string "histograms.ttgamma_prod"

directory="$1"

if [ -z "$directory" ]; then
    echo "Error: Please provide a directory path as an argument"
    exit 1
fi

while read -r folder; do
    file_count=$(find "$folder" -type f | wc -l)
    if [ $file_count -ne 74 ]; then
        echo -n "$folder has $file_count files, "
        if find "$folder" -type f -exec grep -q "histograms.ttgamma_prod" {} \; ; then
            echo "contains a file containing the string 'histograms.ttgamma_prod'"
        else
            echo "does not contain a file containing the string 'histograms.ttgamma_prod'"
        fi
    fi
done < <(find "$directory" -type d -mindepth 1)
