#! /bin/bash

trex-fitter n 5.config  #to get  the ntuples/histograms
sleep 10
trex-fitter d 5.config  #to make the plots
sleep 10
trex-fitter w 5.config  #to creeate the workspace
sleep 10
trex-fitter f 5.config  #to do the fitting
sleep 10
trex-fitter p 5.config  #to produce post-fits 
sleep 10

 


