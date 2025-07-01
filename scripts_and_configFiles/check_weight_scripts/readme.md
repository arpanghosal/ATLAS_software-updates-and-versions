The overall script goes like this:

1. check_weight.sh > sets up env (take care with paths and ROOT version) and runs the weights.py 
2. weights.py > python script to read all trees in all root files and print out the weights and sum and averages to "weight_sum_averages.txt".
3. read_txt.py > python script to parse weight_sum_averages.txt and produce a more condensed "sums_average.txt" file with weight information for each ROOT file.

weight_values_nominal.txt >> not sure why this was, but maybe just for nominal values
07 Aug 2023:
I have prepared weights.py to read weights from ntuples in bulk. All weights in weight_names array have values near around 1, not even negative. So it should be fine.
