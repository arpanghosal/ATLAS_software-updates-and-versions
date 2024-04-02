#! /bin/bash

trex-fitter n ttH2015_ljets.config  #to get  the ntuples/histograms
tree >> folders.txt 
echo "------------------------" >> folders.txt
sleep 10
trex-fitter d ttH2015_ljets.config  #to make the plots
tree >> folders.txt 
echo "------------------------" >> folders.txt
sleep 10
trex-fitter w ttH2015_ljets.config  #to creeate the workspace
tree >> folders.txt 
echo "------------------------" >> folders.txt
sleep 10
trex-fitter f ttH2015_ljets.config  #to do the fitting
tree >> folders.txt 
echo "------------------------" >> folders.txt
sleep 10
#trex-fitter p ttH2015_ljets.config  #to produce post-fits 
#tree >> folders.txt 
#echo "------------------------" >> folders.txt
#sleep 10

 


