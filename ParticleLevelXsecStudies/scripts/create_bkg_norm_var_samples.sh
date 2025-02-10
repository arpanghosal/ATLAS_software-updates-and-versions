#!/usr/bin/env bash
run_over_SR () {
  binning=$2
  ##Wty
  #echo "processing Wty"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.Wty.$binning.root --outfile $1/nominal_9999/histograms.Wty.$binning --norm 50
  ##Wt_inclusive
  #echo "processing Wt_inclusive"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.wt_inclusive.$binning.root --outfile $1/nominal_9999/histograms.wt_inclusive.$binning --norm 50
  ## single top 
  #echo "processing singletop s channel"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.singletop_schan.$binning.root --outfile $1/nominal_9999/histograms.singletop_schan.$binning --norm 50
  #echo "processing singletop t channel"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.singletop_tchan.$binning.root --outfile $1/nominal_9999/histograms.singletop_tchan.$binning --norm 50
  ##Wy
  #echo "processing Wy"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.wgamma.$binning.root --outfile $1/nominal_9999/histograms.wgamma.$binning --norm 20
  ## ttbar
  #echo "processing ttbar"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.ttbar.$binning.root --outfile $1/nominal_9999/histograms.ttbar.$binning --norm 6 

  ## ttgamma_dec
  echo "processing ttgamma_dec"
  #binning="nominal_from_fine"
  python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.ttgamma_dec.$binning.root --outfile $1/nominal_9999/histograms.ttgamma_dec.$binning --norm 20
  ## for variable weights; different weight for different bins
  #python create_bkg_norm_var_samples_tty_dec.py --rootfile $1/nominal_9999/histograms.ttgamma_dec.$binning.root --outfile $1/nominal_9999/histograms.ttgamma_dec.$binning --norm 20

  ## ttV
  #echo "processing ttv"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.ttv.$binning.root --outfile $1/nominal_9999/histograms.ttv.$binning --norm 50
  ### Zgamma
  #echo "processing zgamma"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.zgamma.$binning.root --outfile $1/nominal_9999/histograms.zgamma.$binning --norm 50
  ## diboson
  #echo "processing diboson"
  #python create_bkg_norm_var_samples.py --rootfile $1/nominal_9999/histograms.diboson.$binning.root --outfile $1/nominal_9999/histograms.diboson.$binning --norm 50
}

# be mindful I am using local eos folder here
echo ">>>>>>>>>>>>>>>>>>>>>>>>>>>>> processing tty_CR <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" "Fine_Binning_1"
run_over_SR "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples_tmp/v12/Unfolding_inputs_v13_v1/tty_CR/" "Fine_Binning_1"
echo ">>>>>>>>>>>>>>>>>>>>>>>>>>>>> processing tty_dec_CR <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" "Fine_Binning_1"
run_over_SR "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples_tmp/v12/Unfolding_inputs_v13_v1/tty_dec_CR/" "Fine_Binning_1"
echo ">>>>>>>>>>>>>>>>>>>>>>>>>>>>> processing fake_CR <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" "Fine_Binning_1"
run_over_SR "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples_tmp/v12/Unfolding_inputs_v13_v1/fakes_CR/" "Fine_Binning_1"
echo ">>>>>>>>>>>>>>>>>>>>>>>>>>>>> processing other photon CR <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<" "Fine_Binning_1"
run_over_SR "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples_tmp/v12/Unfolding_inputs_v13_v1/other_photons_CR/" "Fine_Binning_1"

# for testing
#python create_bkg_norm_var_samples.py --rootfile histograms.Wty.root --outfile histograms.Wty --norm 50
