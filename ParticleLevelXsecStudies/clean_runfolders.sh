#!/usr/bin/env bash
run_folders="run1 run2 run3 run4 run11 run21 run31 run41"

for folder in $run_folders
do
  echo $folder
  rm -r $folder/*.sub $folder/job*.py $folder/*.sh $folder/*.txt $folder/*sha* $folder/*.log
  rm -r $folder/tmp/*.log 
done

find . -name "*.pyc" -delete

