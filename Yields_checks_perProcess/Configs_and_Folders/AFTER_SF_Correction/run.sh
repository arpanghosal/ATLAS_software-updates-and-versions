#!/bin/bash/

#args=("process_ttgamma_NLO.config"  "process_ttgamgam.config"  "process_ttgamma_dec_LO.config")

args=("process_Vgamma.config"   "process_Wjets.config"    "process_Zjets.config"    "process_diboson.config"    "process_ttV.config"    "process_ttbar.config")

for arg in "${args[@]}"; do
    trex-fitter n  "$arg" 
    trex-fitter w  "$arg"
    trex-fitter d  "$arg"
done

