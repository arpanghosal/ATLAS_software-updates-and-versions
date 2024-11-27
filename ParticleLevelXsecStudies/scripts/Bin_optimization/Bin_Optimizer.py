#!/usr/bin/env python3

"""
Bin_Optimizer.py
This class helps to optimize bin based on two criterion
  - Statitstical uncertatiny in particle level bin is less than 10%
                      or
  - Relative error in bins should be less than 0.5 
  - Width of the bin should be more than twice the resolution of the bin
"""

import ROOT
import math
from array import *

debug  = True 

stat_threshold = 12.0

def divide_by_bin_width(histogram):
    # Create a new histogram to avoid changing the original one
    hnew = histogram.Clone()

    for bin in range(1, histogram.GetNbinsX()+1):
        # Get bin content and width
        content = histogram.GetBinContent(bin)
        width = histogram.GetXaxis().GetBinWidth(bin)

        # Set new bin content
        hnew.SetBinContent(bin, content / width if width else 0)
        hnew.SetBinError(bin, math.sqrt(content/width) if width else 0)

    return hnew


class Bin_Optimizer:

  def __init__(self, hisogram, hisogram_response) -> None:
    self.hist = hisogram
    self.hist_response = hisogram_response
    self.optimized_bins = []
    self.last_bin_edge =  0
  
  def opmize_a_bin(self, start_bin) -> int: # make bin boundary so that the stat uncertainty is less than 10%
    next_nbins_to_merge = 0
    xaxis = self.hist.GetXaxis() # Get the bin object for the bin
    stat_error_in_bin  = 0
    content_in_bin = 0
    start_bin_response = start_bin
    while True:
      #stat_error_in_bin = self.hist.GetBinError(start_bin)
      #content_in_bin = self.hist.GetBinContent(start_bin)
      content_in_bin = self.hist.GetBinContent(start_bin)*self.hist_response.GetBinContent(int(start_bin_response/2), int(start_bin_response/2))
      stat_error_in_bin = math.sqrt(content_in_bin) 
      if content_in_bin == 0:
        start_bin_response = (start_bin_response + 1)
        continue
         
      error_in_percentage = (stat_error_in_bin*100/content_in_bin)
      if debug: print("stat_error_in_bin: {} \t content_in_bin: {} \t error_in_percentage: {}".format(stat_error_in_bin, content_in_bin, error_in_percentage))
      if (start_bin + next_nbins_to_merge) >= self.hist.GetNbinsX():
        break
      if not error_in_percentage < stat_threshold: 
        next_nbins_to_merge = next_nbins_to_merge + 1
        start_bin_response = (start_bin_response + 1)
        self.hist.AddBinContent(start_bin, self.hist.GetBinContent(start_bin + next_nbins_to_merge))
        if debug: print("next_nbins_to_merge : {} \t last bin got merged: {} ".format(next_nbins_to_merge, start_bin + next_nbins_to_merge))
      else:
        break

    value = [xaxis.GetBinLowEdge(start_bin), content_in_bin, stat_error_in_bin] # make a list of lowedge, content, error; in next line create a list of this list
    self.optimized_bins.append(value)
    self.last_bin_edge = xaxis.GetBinUpEdge(self.hist.GetNbinsX()) # find the last bin limit
    return start_bin + next_nbins_to_merge 
  
  def print_optimized_bins(self) -> None:
    for index_ in range(len(self.optimized_bins)):
      if debug: print(" Bin lowedge: {} \t Bin content: {} \t Bin error: {} \n".format(self.optimized_bins[index_][0], self.optimized_bins[index_][1], self.optimized_bins[index_][2]))
  
  def get_optimized_bins(self) -> list:
    return self.optimized_bins

  def get_optimized_bins_edges(self) -> list:
    list_bin_edges= []
    for index_ in range(len(self.optimized_bins)):
      list_bin_edges.append(self.optimized_bins[index_][0])

    list_bin_edges.append(self.last_bin_edge)

    return list_bin_edges

  def get_bincontent_error(self) -> list:
    list_bin_content_error= []
    for index_ in range(len(self.optimized_bins)):
      list_bin_content_error.append([self.optimized_bins[index_][1], self.optimized_bins[index_][2]])

    return list_bin_content_error


  def get_optimized_hist(self):
    bin_edges = array('d',self.get_optimized_bins_edges())

    nbins = len(bin_edges) - 1
    bin_content_error = self.get_bincontent_error()
    hist = ROOT.TH1F("hist", "optimized bin width ", nbins, bin_edges)
    for index_ in range(len(bin_content_error)):
      hist.SetBinContent(index_+1, bin_content_error[index_][0]) # because in root the bin start from 1
      hist.SetBinError(index_+1, bin_content_error[index_][1]) # because in root the bin start from 1
      if debug: print("bin: {} \t bin content: {} \t bin error: {} ".format(index_ + 1, bin_content_error[index_][0], bin_content_error[index_][1]))

    return hist

  """
  calculate total migration and also calcualte that no weird migration in a single bin
  """
  def migration_of_events(self):
    pass


def do_binning_optimization(hist, hist_res):
  #hist = ROOT.TH1F("hist", "Histogram Title", 100, 0, 3)
  canvas = ROOT.TCanvas()
  canvas.Divide(1,2)
  canvas.cd(1)
  #hist.FillRandom("gaus",5000)
  hist.Draw("hist e")
  hist_clone = hist.Clone()
  hist_res_clone = hist_res.Clone()
  bin_optimizer = Bin_Optimizer(hist_clone, hist_res_clone)
  
  start_bin = 1 # FIXME
  while True:
    bin_merged_till = bin_optimizer.opmize_a_bin(start_bin)
    start_bin = bin_merged_till 
    if debug: print(" --------------- first bin merged till: {} --------------------".format(bin_merged_till))
    if bin_merged_till >= hist_clone.GetNbinsX():
      break
    else:
      continue
  
  bin_optimizer.print_optimized_bins()
  optimized_hist = bin_optimizer.get_optimized_hist()
  canvas.cd(2)
  optimized_hist_divided_by_bin_width = divide_by_bin_width(optimized_hist)
  optimized_hist_divided_by_bin_width.Draw("hist e")
  canvas.SaveAs("tmp.png")
 


def run():
  #rootfile_SR1= "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v12/tty_CR/nominal_9999/histograms.ttgamma_prod.Fine_Binning_1.root"
  rootfile_SR1= "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v11/tty_CR/nominal_9999/histograms.ttgamma_prod.Fine_Binning_1.root"
  #rootfile_SR2= "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v11/tty_dec_CR/nominal_9999/histograms.ttgamma_prod.Fine_Binning_1.root"
  #rootfile_SR3= "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v11/fakes_CR/nominal_9999/histograms.ttgamma_prod.Fine_Binning_1.root"
  #rootfile_SR4= "/home/bm863639/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v11/other_photons_CR/nominal_9999/histograms.ttgamma_prod.Fine_Binning_1.root"
  #rootfile_SR5= "/home/bm863639/eos/physics_analysis/tty/Dilepton/Unfolding_samples/Unfolding_inputs_v12_v11/NN06/CR_sig/histograms.ttgamma_prod.Fine_Binning_1.root"
  #rootfile_SR6= "/home/bm863639/eos/physics_analysis/tty/Dilepton/Unfolding_samples/Unfolding_inputs_v12_v11/NN06/CR_bkg/histograms.ttgamma_prod.Fine_Binning_1.root"
  #rootfile = "/afs/cern.ch/user/b/bmondal/eos/physics_analysis/tty/Dilepton/Unfolding_samples/Unfolding_inputs_v12_v10/NN06/CR_bkg/nominal_9999/histograms.ttgamma_prod.Fine_Binning_1.root"


  #rootfile_SR1= "/home/bm863639/eos/physics_analysis/tty/Dilepton/Unfolding_samples/Unfolding_inputs_v12_v11/NN06/CR_sig/histograms.ttgamma_prod.Fine_Binning_1.root"


  file_SR1= ROOT.TFile.Open(rootfile_SR1)
  #file_SR2= ROOT.TFile.Open(rootfile_SR2)
  #file_SR3= ROOT.TFile.Open(rootfile_SR3)
  #file_SR4= ROOT.TFile.Open(rootfile_SR4)
  #file_SR5= ROOT.TFile.Open(rootfile_SR5)
  #file_SR6= ROOT.TFile.Open(rootfile_SR6)


  #file_SR1= ROOT.TFile.Open(rootfile_SR1)

  histo_name = ["hist_part_ph_pt_full_weighted"]#,"hist_reco_ph_eta_full_weighted","hist_reco_drphb_full_weighted"]
  histo_name_response = ["h2_response_matrix_ph_pt"]#,"hist_reco_ph_eta_full_weighted","hist_reco_drphb_full_weighted"]
  #histo_particle_ph_pt = file.Get("particle/{}".format(histo_name))
 
  #file_ = ROOT.TFile.Open("output.root","RECREATE")
  #file_.cd()
  #for hist in histo_name:
  histo_SR1_ph_pt = file_SR1.Get("particle/{}".format(histo_name[0]))
  histo_SR1_ph_pt_res = file_SR1.Get("{}".format(histo_name_response[0]))
  #histo_SR2_ph_pt = file_SR2.Get("Reco/{}".format(hist))
  #histo_SR3_ph_pt = file_SR3.Get("Reco/{}".format(hist))
  #histo_SR4_ph_pt = file_SR4.Get("Reco/{}".format(hist))
  #histo_SR5_ph_pt = file_SR5.Get("Reco/{}".format(hist))
  #histo_SR6_ph_pt = file_SR6.Get("Reco/{}".format(hist))

  #histo_SR1_ph_pt.Add(histo_SR2_ph_pt)
  #histo_SR1_ph_pt.Add(histo_SR3_ph_pt)
  #histo_SR1_ph_pt.Add(histo_SR4_ph_pt)
  #histo_SR1_ph_pt.Add(histo_SR5_ph_pt)
  #histo_SR1_ph_pt.Add(histo_SR6_ph_pt)

  #histo_SR1_ph_pt.Write()
  #file_.Close()

  # call the binning optimization for this histogram
  do_binning_optimization(histo_SR1_ph_pt, histo_SR1_ph_pt_res)





if __name__=="__main__":
  run()
