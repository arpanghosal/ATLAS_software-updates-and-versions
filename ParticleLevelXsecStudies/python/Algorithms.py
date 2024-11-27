from Algorithm import Algorithm
from ROOT import TH1D, TH2D
from log import *
from array import *

# -----------------------------------
class AlgDefault(Algorithm):
 """ Default set of histograms
 """
 def __init__(self, name = "nominal_binning"):
  log_s(3,"INFO", "entering Algorithms.py::Reco_particle_matched::__init__()")
  # call inherited constructor
  Algorithm.__init__(self, name)
  log_s(3,"INFO", "exiting Algorithms.py::Reco_particle_matched::__init__()")

 # pt
  xbin_pt = array('d',[20, 40, 60, 75, 95, 115, 135, 160, 200, 260, 500])
  ybin_pt = array('d',[20, 40, 60, 75, 95, 115, 135, 160, 200, 260, 500])
  xbinnumber_pt = len(xbin_pt) - 1
  ybinnumber_pt = len(xbin_pt) - 1

  # eta
  xbins_eta = array('d',[0.0, 0.2, 0.4, 0.6, 0.8, 1.0, 1.2, 1.7, 2.37])
  ybins_eta = array('d',[0.0, 0.2, 0.4, 0.6, 0.8, 1.0, 1.2, 1.7, 2.37])
  xbinnum_eta = len(xbins_eta) - 1
  ybinnum_eta = len(ybins_eta) - 1

  # deltaR
  xbins_dr = array('d',[0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4])
  ybins_dr = array('d',[0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4])
  xbinnum_dr = len(xbins_dr) - 1
  ybinnum_dr = len(ybins_dr) - 1

  # deltaR1
  xbins_dr1 = array('d',[0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4])
  ybins_dr1 = array('d',[0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4])
  xbinnum_dr1 = len(xbins_dr1) - 1
  ybinnum_dr1 = len(ybins_dr1) - 1

  # deltaR(ph,b)
  xbins_drphb = array('d',[0.4,0.8,1.3,1.9,2.6,3.4])
  ybins_drphb = array('d',[0.4,0.8,1.3,1.9,2.6,3.4])
  xbinnum_drphb = len(xbins_drphb) - 1
  ybinnum_drphb = len(ybins_drphb) - 1

  # pt(j1)
  xbins_ptj1 = array('d',[25,80,140,200,300,450])
  ybins_ptj1 = array('d',[25,80,140,200,300,450])
  xbinnum_ptj1 = len(xbins_ptj1) - 1
  ybinnum_ptj1 = len(ybins_ptj1) - 1

  # Only reco level hists; this is only for Data/MC comparison
  xaxis_titles_reco = ["no cut", "efake passed", "prompt photon passed", "hfake photon passed", "tty_prod_CR passed", "tty_dec_CR passed", "fakes_CR passed",
   "other_y_CR passed", "ph pt eta cut passed", "ejet start; pt eta cut ", "njet cut passed", "nbjet cut passed", "drlph passed", "zmass passed", "ejet end; mujet pt eta", "mujet njet passed", 
   "mujet nbjet passed", "mujet drlph passed"]
  self.alg.hist_cutflow_reco = TH1D("hist_cutflow_reco", "cuflow ", 19, 0, 19)
  # set bin label
  for i in range(len(xaxis_titles_reco)-1):
      self.alg.hist_cutflow_reco.GetXaxis().SetBinLabel(i, xaxis_titles_reco[i])
  xaxis_titles_part = ["no cut", "ejet; pt eta", "ejet; njet", "ejet; nbjet", "ejet; deltaR(l,ph)", "", "mujet; pt eta", "mujet; njet", "mujet; nbjet", "mujet; deltaR(l,ph)"]
  self.alg.hist_cutflow_part = TH1D("hist_cutflow_part", "cuflow ", 19, 0, 19)
  # set bin label
  for i in range(len(xaxis_titles_part)-1):
    self.alg.hist_cutflow_part.GetXaxis().SetBinLabel(i, xaxis_titles_part[i])

  # Only reco level hists; this is only for Data/MC comparison
  self.alg.hist_reco_pt_el = TH1D("hist_reco_pt_el",";P_{T}(el) [GeV]; Events", xbinnumber_pt, xbin_pt)
  self.alg.hist_reco_pt_mu = TH1D("hist_reco_pt_mu",";P_{T}(#mu) [GeV]; Events", xbinnumber_pt, xbin_pt)
  self.alg.hist_reco_eta_el = TH1D("hist_reco_eta_el",";|#eta(el)|(reco); Events", xbinnum_eta, xbins_eta)
  self.alg.hist_reco_eta_mu  = TH1D("hist_reco_eta_mu",";|#eta(#mu)|(reco); Events", xbinnum_eta, xbins_eta)
  self.alg.hist_reco_phi_el = TH1D("hist_reco_phi_el",";|#phi(el)|(reco); Events", 20, -4.0, 4.0)
  self.alg.hist_reco_phi_mu  = TH1D("hist_reco_phi_mu",";|#phi(#mu)|(reco); Events", 20, -4.0, 4.0)
  self.alg.hist_reco_event_met = TH1D("hist_reco_event_met",";MET; Events", 25, 0, 500)
  self.alg.hist_reco_event_mwt = TH1D("hist_reco_event_mwt",";MWT; Events", 5, 0, 200)
  self.alg.hist_reco_nbjets = TH1D("hist_reco_nbjets",";n_{bjets}; Events", 10,0 ,10)
  self.alg.hist_reco_njets = TH1D("hist_reco_njets",";n_{jets}; Events", 10,0 ,10)
  self.alg.hist_reco_event_ht = TH1D("hist_reco_event_ht",";HT; Events", 12, 0, 1200)
  self.alg.hist_reco_pt_jet = TH1D("hist_reco_pt_jet",";P_{T}(jet) [GeV]; Events", xbinnumber_pt, xbin_pt)
  self.alg.hist_reco_eta_jet = TH1D("hist_reco_eta_jet",";|#eta(jet)|(reco); Events", xbinnum_eta, xbins_eta)
  self.alg.hist_reco_mphl= TH1D("hist_reco_mphl",";m_{#gamma,l}; Events", 30, 0, 300)

  self.alg.h_reco_pt_ljet = TH1D("h_reco_pt_ljet",";P_{T}(ljet) [GeV]; Events", xbinnumber_pt, xbin_pt)
  self.alg.h_reco_pt_cjet = TH1D("h_reco_pt_cjet",";P_{T}(cjet) [GeV]; Events", xbinnumber_pt, xbin_pt)
  self.alg.h_reco_pt_bjet = TH1D("h_reco_pt_bjet",";P_{T}(bjet) [GeV]; Events", xbinnumber_pt, xbin_pt)


  # Unfolding histograms; reco and particle level histograms

  self.alg.hist_event_weights= TH1D("hist_event_weights", "hist_event_weights", 9999999, 0, 9999999) 
  # ph_pt
  self.alg.hist_reco_ph_pt_full_weighted = TH1D("hist_reco_ph_pt_full_weighted", ";P_{T}(#gamma) [GeV]; Events", xbinnumber_pt, xbin_pt)
  self.alg.hist_part_ph_pt_full_weighted = TH1D("hist_part_ph_pt_full_weighted", ";P_{T}(#gamma) [GeV]; Events", xbinnumber_pt, xbin_pt)
  self.alg.h2_ph_pt_reco_part_full_weighted = TH2D("h2_ph_pt_reco_part_full_weighted", ";P_{T}(#gamma)(reco) [GeV] ;P_{T}(#gamma)(particle) [GeV]", xbinnumber_pt, xbin_pt, ybinnumber_pt, ybin_pt)
  self.alg.h1_efficiency = TH1D("h1_efficiency", ";efficiency;passed reco/passed particle", xbinnumber_pt, xbin_pt)

  # ph_eta
  self.alg.hist_reco_ph_eta_full_weighted = TH1D("hist_reco_ph_eta_full_weighted", ";|#eta(#gamma)|(reco); Events", xbinnum_eta, xbins_eta)
  self.alg.hist_part_ph_eta_full_weighted = TH1D("hist_part_ph_eta_full_weighted", ";|#eta(#gamma)|(reco); Events", xbinnum_eta, xbins_eta)
  self.alg.h2_ph_eta_reco_part_full_weighted = TH2D("h2_ph_eta_reco_part_full_weighted", ";|#eta(#gamma)|(reco) ;|#eta(#gamma)|(particle) ", xbinnum_eta, xbins_eta, ybinnum_eta, ybins_eta)

  # deltaR(y,l1)
  self.alg.hist_reco_ph_drphl1_full_weighted = TH1D("hist_reco_ph_drphl1_full_weighted", ";#Delta R(#gamma,l1); Events", xbinnum_dr1, xbins_dr1)
  self.alg.hist_part_ph_drphl1_full_weighted = TH1D("hist_part_ph_drphl1_full_weighted", ";#Delta R(#gamma,l1); Events", xbinnum_dr1, xbins_dr1)
  self.alg.h2_ph_drphl1_reco_part_full_weighted  = TH2D("h2_ph_drphl1_reco_part_full_weighted", "#Delta R(#gamma,l1)(reco); #Delta R(#gamma,l1)(part)", xbinnum_dr1, xbins_dr1, ybinnum_dr1, ybins_dr1)

  # total number of events passed
  self.alg.hist_events = TH1D("hist_events", "total number of events passed", 10, 0, 10)

  # min deltaR(y,b)
  self.alg.hist_reco_drphb_full_weighted = TH1D("hist_reco_drphb_full_weighted", ";min #Delta R(#gamma,b); Events", xbinnum_drphb, xbins_drphb)
  self.alg.hist_part_drphb_full_weighted = TH1D("hist_part_drphb_full_weighted", ";min #Delta R(#gamma,b); Events", xbinnum_drphb, xbins_drphb)
  self.alg.h2_drphb_reco_part_full_weighted  = TH2D("h2_drphb_reco_part_full_weighted","min #Delta R(#gamma,b)(reco); #Delta R(#gamma,l)(part)", xbinnum_drphb, xbins_drphb, ybinnum_drphb, ybins_drphb)

  # min deltaR(l,j) any lepton and any jet
  self.alg.hist_reco_drlj_full_weighted = TH1D("hist_reco_drlj_full_weighted", ";min #Delta R(l,j); Events", xbinnum_drphb, xbins_drphb)
  self.alg.hist_part_drlj_full_weighted = TH1D("hist_part_drlj_full_weighted", ";min #Delta R(l,j); Events", xbinnum_drphb, xbins_drphb)
  self.alg.h2_drlj_reco_part_full_weighted  = TH2D("h2_drlj_reco_part_full_weighted","min #Delta R(l,j)(reco); #Delta R(l,j)(part)", xbinnum_drphb, xbins_drphb, ybinnum_drphb, ybins_drphb)

  # leading jet_pt
  self.alg.hist_reco_j1_pt_full_weighted = TH1D("hist_reco_j1_pt_full_weighted",";P_{T}(leading jet) [GeV]; Events", xbinnum_ptj1, xbins_ptj1)
  self.alg.hist_part_j1_pt_full_weighted = TH1D("hist_part_j1_pt_full_weighted",";P_{T}(leading jet) [GeV]; Events", xbinnum_ptj1, xbins_ptj1)
  self.alg.h2_j1_pt_reco_part_full_weighted = TH2D("h2_j1_pt_reco_part_full_weighted", ";P_{T}(leading jet)(reco) [GeV] ;P_{T}(leading jet)(particle) [GeV]", xbinnum_ptj1, xbins_ptj1, ybinnum_ptj1, ybins_ptj1)

  xbinnumber_pt_fout = 10
  xbin_pt_fout = array('d',[20, 40, 60, 75, 95, 115, 135, 160, 200, 260, 500])

  self.alg.h_fout_ph_pt_full_weighted = TH1D("h_fout_ph_pt_full_weighted", ";P_{T}(#gamma) [GeV]; Events", xbinnumber_pt_fout, xbin_pt_fout)

class Nominal_Binning(AlgDefault):
 """ Default set of histograms
 """
 def __init__(self, name = "Nominal_Binning"):
  # call inherited constructor
  AlgDefault.__init__(self, name)

class Fine_Binning(AlgDefault):

  def __init__(self, name="Fine_Binning_1"):
    AlgDefault.__init__(self,name)
    ptph_low = 20
    ptph_up = 500
    xbinnumber_ptph = 1#len(xbin_pt) - 1
    ybinnumber_ptph = 1#len(xbin_pt) - 1

    # eta
    eta_low = 0.0
    eta_up = 2.37
    xbinnum_eta = 1#len(xbins_eta) - 1
    ybinnum_eta = 1#len(ybins_eta) - 1

    # deltaR
    dr_low = 0.4
    dr_up = 6.0
    xbinnum_dr = 56##len(xbins_dr) - 1
    ybinnum_dr = 56##len(ybins_dr) - 1

  
    # pt(j1)
    ptj1_low = 25
    ptj1_up = 450
    xbinnum_ptj1 = 425#len(xbins_ptj1) - 1
    ybinnum_ptj1 = 425#len(ybins_ptj1) - 1
    
    xbinnumber_pt_fout = 10
    xbin_pt_fout = array('d',[20, 40, 60, 75, 95, 115, 135, 160, 200, 260, 500])

    self.alg.hist_event_weights= TH1D("hist_event_weights", "hist_event_weights", 10000, -100, 100)
    # ph_pt
    self.alg.hist_reco_ph_pt_full_weighted = TH1D("hist_reco_ph_pt_full_weighted", ";P_{T}(#gamma) [GeV]; Events", xbinnumber_ptph, ptph_low, ptph_up)
    self.alg.hist_part_ph_pt_full_weighted = TH1D("hist_part_ph_pt_full_weighted", ";P_{T}(#gamma) [GeV]; Events", xbinnumber_ptph, ptph_low, ptph_up)
    self.alg.h2_ph_pt_reco_part_full_weighted = TH2D("h2_ph_pt_reco_part_full_weighted", ";P_{T}(#gamma)(reco) [GeV] ;P_{T}(#gamma)(particle) [GeV]", xbinnumber_ptph, ptph_low, ptph_up, ybinnumber_ptph, ptph_low, ptph_up)
    self.alg.h1_fout_ph_pt_reco_part_full_weighted = TH1D("h1_fout_ph_pt_reco_part_full_weighted", ";P_{T}(#gamma)(reco) [GeV] ;P_{T}(#gamma)(particle) [GeV]", xbinnumber_ptph, ptph_low, ptph_up)

    # ph_eta
    self.alg.hist_reco_ph_eta_full_weighted = TH1D("hist_reco_ph_eta_full_weighted", ";|#eta(#gamma)|(reco); Events", xbinnum_eta, eta_low, eta_up)
    self.alg.hist_part_ph_eta_full_weighted = TH1D("hist_part_ph_eta_full_weighted", ";|#eta(#gamma)|(reco); Events", xbinnum_eta, eta_low, eta_up)
    self.alg.h2_ph_eta_reco_part_full_weighted = TH2D("h2_ph_eta_reco_part_full_weighted", ";|#eta(#gamma)|(reco) ;|#eta(#gamma)|(particle) ", xbinnum_eta, eta_low, eta_up, ybinnum_eta, eta_low, eta_up)
    self.alg.h1_fout_ph_eta_reco_part_full_weighted = TH1D("h1_fout_ph_eta_reco_part_full_weighted", ";|#eta(#gamma)|(reco) ;|#eta(#gamma)|(particle) ", xbinnum_eta, eta_low, eta_up)

    # deltaR(y,l1)
    self.alg.hist_reco_ph_drphl1_full_weighted = TH1D("hist_reco_ph_drphl1_full_weighted", ";#Delta R(#gamma,l1); Events", xbinnum_dr, dr_low, dr_up)
    self.alg.hist_part_ph_drphl1_full_weighted = TH1D("hist_part_ph_drphl1_full_weighted", ";#Delta R(#gamma,l1); Events", xbinnum_dr, dr_low, dr_up)
    self.alg.h2_ph_drphl1_reco_part_full_weighted  = TH2D("h2_ph_drphl1_reco_part_full_weighted", "#Delta R(#gamma,l1)(reco); #Delta R(#gamma,l1)(part)", xbinnum_dr, dr_low, dr_up, ybinnum_dr, dr_low, dr_up)
    self.alg.h1_fout_ph_drphl1_reco_part_full_weighted  = TH1D("h1_fout_ph_drphl1_reco_part_full_weighted", "#Delta R(#gamma,l1)(reco); #Delta R(#gamma,l1)(part)", xbinnum_dr, dr_low, dr_up)

    # min deltaR(y,b)
    self.alg.hist_reco_drphb_full_weighted = TH1D("hist_reco_drphb_full_weighted", ";min #Delta R(#gamma,b); Events", xbinnum_dr, dr_low, dr_up)
    self.alg.hist_part_drphb_full_weighted = TH1D("hist_part_drphb_full_weighted", ";min #Delta R(#gamma,b); Events", xbinnum_dr, dr_low, dr_up)
    self.alg.h2_drphb_reco_part_full_weighted  = TH2D("h2_drphb_reco_part_full_weighted","min #Delta R(#gamma,b)(reco); #Delta R(#gamma,l)(part)", xbinnum_dr, dr_low, dr_up, ybinnum_dr, dr_low, dr_up)
    self.alg.h1_fout_drphb_reco_part_full_weighted  = TH1D("h1_fout_drphb_reco_part_full_weighted","min #Delta R(#gamma,b)(reco); #Delta R(#gamma,l)(part)", xbinnum_dr, dr_low, dr_up)
  
    # min deltaR(l,j) any lepton and any jet
    self.alg.hist_reco_drlj_full_weighted = TH1D("hist_reco_drlj_full_weighted", ";min #Delta R(l,j); Events", xbinnum_dr, dr_low, dr_up)
    self.alg.hist_part_drlj_full_weighted = TH1D("hist_part_drlj_full_weighted", ";min #Delta R(l,j); Events", xbinnum_dr, dr_low, dr_up)
    self.alg.h2_drlj_reco_part_full_weighted  = TH2D("h2_drlj_reco_part_full_weighted","min #Delta R(l,j)(reco); #Delta R(l,j)(part)", xbinnum_dr, dr_low, dr_up, ybinnum_dr, dr_low, dr_up)
    self.alg.h1_fout_drlj_reco_part_full_weighted  = TH1D("h1_fout_drlj_reco_part_full_weighted","min #Delta R(l,j)(reco); #Delta R(l,j)(part)", xbinnum_dr, dr_low, dr_up)
  
    # leading jet_pt
    self.alg.hist_reco_j1_pt_full_weighted = TH1D("hist_reco_j1_pt_full_weighted",";P_{T}(leading jet) [GeV]; Events", xbinnum_ptj1, ptj1_low, ptj1_up)
    self.alg.hist_part_j1_pt_full_weighted = TH1D("hist_part_j1_pt_full_weighted",";P_{T}(leading jet) [GeV]; Events", xbinnum_ptj1, ptj1_low, ptj1_up)
    self.alg.h2_j1_pt_reco_part_full_weighted = TH2D("h2_j1_pt_reco_part_full_weighted", ";P_{T}(leading jet)(reco) [GeV] ;P_{T}(leading jet)(particle) [GeV]", xbinnum_ptj1, ptj1_low, ptj1_up, ybinnum_ptj1, ptj1_low, ptj1_up)
    self.alg.h1_fout_j1_pt_reco_part_full_weighted = TH1D("h1_fout_j1_pt_reco_part_full_weighted", ";P_{T}(leading jet)(reco) [GeV] ;P_{T}(leading jet)(particle) [GeV]", xbinnum_ptj1, ptj1_low, ptj1_up)

    self.alg.h_reco_pt_ljet = TH1D("h_reco_pt_ljet",";P_{T}(ljet) [GeV]; Events", xbinnum_ptj1, ptj1_low, ptj1_up)
    self.alg.h_reco_pt_cjet = TH1D("h_reco_pt_cjet",";P_{T}(cjet) [GeV]; Events", xbinnum_ptj1, ptj1_low, ptj1_up)
    self.alg.h_reco_pt_bjet = TH1D("h_reco_pt_bjet",";P_{T}(bjet) [GeV]; Events", xbinnum_ptj1, ptj1_low, ptj1_up)

    self.alg.h_minDr_ph_jet= TH1D("h_minDr_ph_jet",";#Delta R_{min}(#gamma, jet); Events", xbinnum_dr, dr_low, dr_up)

  
