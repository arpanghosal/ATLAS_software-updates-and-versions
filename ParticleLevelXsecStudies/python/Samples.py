from EventLoop import EventLoop
from Algorithm import Algorithm
# Adds the current directory to the Python path; adding run directory
import sys 
sys.path.append('')
#import sys
import os
#sys.path.append(os.getcwd())
from config import *

input_path = Samples["input_path"]
#input_path_signal = Samples["input_path_signal"]
input_path_particle = Samples["input_path_particle"]
#input_path_tty_dec = Samples["input_path_tty_dec"]
#input_path_zgamma_wgamma = Samples["input_path_zgamma_wgamma"]
#input_path_muR_muF_pdf_signal = Samples["input_path_muR_muF_pdf_signal"]
#input_path_muR_muF_pdf_others = Samples["input_path_muR_muF_pdf_others"]

class Samplettyy(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgammagamma")
    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_ttgammagamma_Py8508781.1.root'.format(input_path))
    # add particle level samples which are in differnet files 
    EventLoop.addSamples(self,'{}/mc16*_ttgammagamma_Py8508781.1.root'.format(input_path_particle), only_particlelevel = True)
    #EventLoop.addSamples(self,'{}/output_ttgamma.root'.format("/home/bm863639/eos_in_workspace/tmp/mini_ntuple/comp_with_rivet/"), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True


class Samplettyy_H7(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgammagamma_H7")
    EventLoop.addSamples(self,'{}/mc16*_ttgammagamma_H7508780.1.root'.format(input_path))
    # add particle level samples which are in differnet files 
    EventLoop.addSamples(self,'{}/mc16*_ttgammagamma_H7508780.1.root'.format(input_path_particle), only_particlelevel = True)
    #EventLoop.addSamples(self,'{}/output_ttgamma.root'.format("/home/bm863639/eos_in_workspace/tmp/mini_ntuple/comp_with_rivet/"), only_particlelevel = True)
    #EventLoop.set_execute_particle(self)
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True



class Sample_ttyy_prod_muR_muF(EventLoop):
  def __init__(self, sampleName, index):
    self.name = sampleName
    self.index = index
    # call the inherited constructor
    EventLoop.__init__(self, self.name)
    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_ttgammagamma_Py8508781.1.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_ttgammagamma_Py8508781.1.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True
    self.eventLoop.use_muR_muF_pdf = True
    self.eventLoop.mc_weight_index  = index
    self.eventLoop.event_norm_index = index



class Sampledata(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "data")
    EventLoop.addSamples(self,'{}/data*.root'.format(input_path))
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.for_mc = False

class Sampletty(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgamma_nominal")
    #EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    EventLoop.addSamples(self,'~/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/ljets_v12/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    #EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path_particle), only_particlelevel=True)
    #EventLoop.addSamples(self,'/home/g050378/work/ttgamma-analysis/analysis_framework/ljet_analysis/run1/output_ttgamma_nopassthrough.root', only_particlelevel=True)
    #EventLoop.addSamples(self,'/home/g050378/work/ttgamma-analysis/analysis_framework/ljet_analysis/run1/output_ttgamma_total_ljet30k.root', only_particlelevel=True)
    EventLoop.addSamples(self,'/home/g050378/work/ttgamma-analysis/analysis_framework/ljet_analysis/run1/output_ttgamma_total_ljet30k_noPassThrought.root', only_particlelevel=True)
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True


class Sampletty_nominal_H7(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgamma_nominal_H7")
    #EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    EventLoop.addSamples(self,'~/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/ljets_v12/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_Herwig7410395.1.root'.format(input_path_particle),only_particlelevel=True)
    #EventLoop.set_execute_particle(self)
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True


class Sampletty_prod(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgamma_prod")

    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod504554.*.root'.format(input_path))
    # add particle level samples which are in differnet files 
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod504554.*.root'.format(input_path_particle), only_particlelevel = True)
    #EventLoop.addSamples(self,'{}/output_ttgamma.root'.format("/home/bm863639/eos_in_workspace/tmp/mini_ntuple/comp_with_rivet/"), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class Sampletty_dec(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "ttgamma_dec")
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma*_LO_dec*500800.*.root'.format(input_path))
    # add particle level samples which are in differnet files;
    # only taking the particle level tree from there and Reco level tree being taken from the above line 
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma*_LO_dec*500800.*.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_LO_dec= True

class Sampletty_EFT(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "ttgamma_EFT")
    EventLoop.addSamples(self,'/eos/user/j/jahahn/skim/mc16*_TOPQ1_ttgamma_SMEFT516247.1*.root'.format(input_path))
    # add particle level samples which are in differnet files;
    # only taking the particle level tree from there and Reco level tree being taken from the above line 
    EventLoop.addSamples(self,'/eos/user/j/jahahn/skim/mc16*_TOPQ1_ttgamma_SMEFT516247.1*.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True


## efake sample start
class SampleEfake(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake")
    #EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod504554.*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma*_LO_dec*500800.*.root'.format(input_path))
    #WJets
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Wjets*.root".format(input_path))
    #Wgamma
    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Wgamma*.root".format(input_path)) # using Vgamma below
    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Vgamma*.root".format(input_path))
    # Zjets
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Zjets*.root".format(input_path))
    #Zgamma
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Vgamma*.root".format(input_path))
    ## ttbar
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_ttbar_FS*.root".format(input_path))
    #diboson
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_diboson*.root".format(input_path))
    # ttV
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_ttV*.root".format(input_path))
    # singletop s-chan, tself,-chan
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_singletop_schan*.root".format(input_path))
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_singletop_tchan*.root".format(input_path))
    #Wty
    # add the data samples into the event loop
    #EventLoop.addSamples(self,
    #  '{}/mc16*_TOPQ1_singletop_Wt_inclusive_DR*.root'.format(input_path))
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_tty_NLO_prod(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_tty_NLO_prod")
    #EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod504554.*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleEfake_tty(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_tty")
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    #EventLoop.addSamples(self,'~/eos/physics_analysis/tty/ljet/mini-ntuple/v11//mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True


class SampleEfake_tty_LO_dec(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_tty_LO_dec")
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma*_LO_dec*500800.*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True
    #self.sample_tty_LO_dec = True

class SampleEfake_wjets(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_wjets")
    #WJets
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Wjets*.root".format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_wgamma(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_wgamma")
    #Wgamma
    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Wgamma*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700015*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700016*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700017*.root".format(input_path))

    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Vgamma*.root".format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_zjets(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_zjets")
    # Zjets
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Zjets*.root".format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_zgamma(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_zgamma")
    #Zgamma
    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Zgamma*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700011*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700012*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700013*.root".format(input_path))

    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_ttbar(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_ttbar")
    ## ttbar
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_ttbar_FS*.root".format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_diboson(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_diboson")
    #diboson
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_diboson*.root".format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_ttv(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_ttv")
    # ttV
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_ttV*.root".format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_singletop(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_singletop")
    # singletop s-chan, tself,-chan
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_singletop_schan*.root".format(input_path))
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_singletop_tchan*.root".format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_wt_inclusive(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_wt_inclusive")
    #Wty
    # add the data samples into the event loop
    EventLoop.addSamples(self,
      '{}/mc16*_TOPQ1_singletop_Wt_inclusive_DR*.root'.format(input_path))
    #EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_wty(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "efake_wty")
    #Wty
    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

## efake sample end


## ---------------------- hfake sample start -----------------------------
class SampleHfake_tty_NLO_prod(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_tty_NLO_prod")
    #EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod504554.*.root'.format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleHfake_tty(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_tty")
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    #EventLoop.addSamples(self,'~/eos/physics_analysis/tty/ljet/mini-ntuple/v11//mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_tty_LO_dec(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_tty_LO_dec")
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma*_LO_dec*500800.*.root'.format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True
    #self.eventLoop.sample_tty_LO_dec= True

class SampleHfake_wjets(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_wjets")
    #WJets
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Wjets*.root".format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_wgamma(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_wgamma")
    #Wgamma
    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Wgamma*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700015*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700016*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700017*.root".format(input_path))

    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Vgamma*.root".format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_zjets(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_zjets")
    # Zjets
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Zjets*.root".format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_zgamma(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_zgamma")
    #Zgamma
    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Zgamma*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700011*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700012*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700013*.root".format(input_path))

    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_ttbar(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_ttbar")
    ## ttbar
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_ttbar_FS*.root".format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_diboson(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_diboson")
    #diboson
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_diboson*.root".format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_ttv(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_ttv")
    # ttV
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_ttV*.root".format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_singletop(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_singletop")
    # singletop s-chan, tself,-chan
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_singletop_schan*.root".format(input_path))
    EventLoop.addSamples(self,"{}/mc16*_TOPQ1_singletop_tchan*.root".format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_wt_inclusive(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_wt_inclusive")
    #Wty
    # add the data samples into the event loop
    EventLoop.addSamples(self,
      '{}/mc16*_TOPQ1_singletop_Wt_inclusive_DR*.root'.format(input_path))
    #EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_wty(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake_wty")
    #Wty
    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

## --------------------------------- hfake sample end ------------------------------------


class SampleHfake(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "hfake")
    # add the data samples into the event loop
    #EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_nominal*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod504554.*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma*_LO_dec*500800.*.root'.format(input_path))
    #WJets
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Wjets*.root".format(input_path))
    #Wgamma
    #EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Wgamma*.root".format(input_path)) # using Vgamma
    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Vgamma*.root".format(input_path))
    # Zjets
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Zjets*.root".format(input_path))
    #Zgamma
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*.root".format(input_path))
    ## ttbar
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttbar_FS*.root".format(input_path))
    #diboson
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_diboson*.root".format(input_path))
    # ttV
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttV*.root".format(input_path))
    # singletop s-chan, tself, -chan
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_singletop_schan*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_singletop_tchan*.root".format(input_path))
    #Wty
    # add the data samples into the event loop
    EventLoop.addSamples(self,
      '{}/mc16*_TOPQ1_singletop_Wt_inclusive_DR*.root'.format(input_path))
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    # hfake cuts
    self.eventLoop.hfake_cuts = True

class SamplePromptY_wt_inclusive(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "wt_inclusive")
    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_singletop_Wt_inclusive_DR*.root'.format(input_path))
    #EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_wty(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "Wty")
    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    self.eventLoop.nominal_photon_cuts = True


class SamplePromptY_wjets(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "wjets")
    # add the data samples into the event loop
    #WJets
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Wjets*.root".format(input_path))
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_wgamma(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "wgamma")
    # add the data samples into the event loop
    #Wgamma
    #EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Wgamma*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700015*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700016*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700017*.root".format(input_path))

    #EventLoop.addSamples(self,"{}/mc16*_TOPQ1_Vgamma*.root".format(input_path))
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_zjets(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "zjets")
    # Zjets
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Zjets*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_zgamma(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "zgamma")
    #Zgamma
    #EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Zgamma*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700011*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700012*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700013*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_Vgamma*700014*.root".format(input_path))

    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_ttbar(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttbar")
    ## ttbar
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttbar_FS*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_diboson(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "diboson")
    #diboson
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_diboson*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_ttv(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttv")
    # ttV
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttV*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_ttZ(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttz")
    # ttV
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttV410*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_ttW(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttw")
    # ttV
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttV_new700*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True


class SamplePromptY_singletop(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "singletop")
    # singletop s-chan, tself, -chan
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_singletop_schan*.root".format(input_path))
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_singletop_tchan*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_singletop_schan(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "singletop_schan")
    # singletop s-chan, tself, -chan
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_singletop_schan*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True


class SamplePromptY_singletop_tchan(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "singletop_tchan")
    # singletop s-chan, tself, -chan
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_singletop_tchan*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True


#**********************************************************************************************************
#** Modelling samples
#**********************************************************************************************************
class Sampletty_prod_H7(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgamma_prod_H7")

    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*H7*.root'.format(input_path))
    # add particle level samples which are in differnet files 
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*H7*.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class Sampletty_prod_var3cUp(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgamma_prod_var3cUp")

    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cUp*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cUp*.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class Sampletty_prod_var3cDown(EventLoop):
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgamma_prod_var3cDown")

    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cDown*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cDown*.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class Sampletty_dec_H7(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "ttgamma_dec_H7")

    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*LO_dec*H7*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*LO_dec*H7*.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_LO_dec= True

class SampleWt_inclusive_DS(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "Wt_inclusive_DS")

    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_singletop_Wt_inclusive_DS*.root'.format(input_path))

    self.eventLoop.nominal_photon_cuts = True

class SampleWt_inclusive_Madgraph(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "Wt_inclusive_MadGraph")

    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_singletop_Wt_inclusive_MadGraph*.root'.format(input_path))

    self.eventLoop.nominal_photon_cuts = True

class SampleWty_H7(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "Wty_H7")

    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_Herwig7*.root'.format(input_path))

    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_wt_inclusive_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self, "wt_inclusive_H7")
    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*Wt_inclusive*Herwig7*.root'.format(input_path))
    #EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    self.eventLoop.nominal_photon_cuts = True


#class SampleWty_H7(EventLoop):
#  # """
#  #	event loop over the data samples
#  # """
#  def __init__(self):
#    # call the inherited constructor
#    EventLoop.__init__(self, "Wty_H7")
#
#    # add the data samples into the event loop
#    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_Herwig7*.root'.format(input_path))
#
#    self.eventLoop.nominal_photon_cuts = True
#

class SamplePromptY_ttbar_hdamp_var(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "promptY_ttbar_hdamp_var")

    # add the data samples into the event loop
     ## ttbar
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttbar_hdamp_var*.root".format(input_path))
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_ttbar_aMC(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "promptY_ttbar_aMC")
    ## ttbar
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttbar_aMC*.root".format(input_path))
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_ttbar_pt_hard(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "promptY_ttbar_pt_hard")
    ## ttbar
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttbar_pthard*.root".format(input_path))
    self.eventLoop.nominal_photon_cuts = True


class SamplePromptY_ttbar_H7(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "promptY_ttbar_H7")
    ## ttbar
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttbar_Herwig7*.root".format(input_path))
    self.eventLoop.nominal_photon_cuts = True

class SamplePromptY_ttbar_AFII(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self):
    # call the inherited constructor
    EventLoop.__init__(self, "promptY_ttbar_AFII")
    ## ttbar
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttbar_AFII410470*.root".format(input_path))
    self.eventLoop.nominal_photon_cuts = True

### ============================= efake variation ==============================
class SampleEfake_tty_prod_var3cUp(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_tty_prod_var3c_Up')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cUp*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleEfake_tty_prod_var3cUp(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_tty_prod_var3c_Up')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cUp*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleEfake_tty_prod_var3cDown(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_tty_prod_var3c_Down')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cDown*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleEfake_tty_prod_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_tty_prod_H7')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*H7*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleEfake_tty_dec_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_tty_dec_H7')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*LO_dec*H7*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True
    #self.eventLoop.sample_tty_LO_dec= True

class SampleEfake_ttbar_aMC(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_ttbar_amc')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttbar_aMC*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_ttbar_pt_hard(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_ttbar_pt_hard')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttbar_pthard*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_ttbar_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_ttbar_H7')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttbar_Herwig7*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_hadamp_var(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_ttbar_hdamp_var')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttbar_hdamp_var*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

class SampleEfake_Wty_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'efake_Wty_H7')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_Wty_Herwig7*.root'.format(input_path))
    # efake cuts
    self.eventLoop.efake_cuts = True

### ======================  hfake =======================
class SampleHfake_tty_prod_var3cUp(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_tty_prod_var3c_Up')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cUp*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleHfake_tty_prod_var3cUp(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_tty_prod_var3c_Up')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cUp*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleHfake_tty_prod_var3cDown(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_tty_prod_var3c_Down')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*var3cDown*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleHfake_tty_prod_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_tty_prod_H7')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod*H7*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True

class SampleHfake_tty_dec_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_tty_dec_H7')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*LO_dec*H7*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True
    #self.eventLoop.sample_tty_LO_dec= True

class SampleHfake_ttbar_aMC(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_ttbar_aMC')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttbar_aMC*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_ttbar_pt_hard(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_ttbar_pt_hard')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttbar_pthard*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True



class SampleHfake_ttbar_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_ttbar_H7')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttbar_Herwig7*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_hadamp_var(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_ttbar_hdamp_var')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttbar_hdamp_var*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True

class SampleHfake_Wty_H7(EventLoop):
  def __init__(self):
    EventLoop.__init__(self,'hfake_Wty_H7')
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_Wty_Herwig7*.root'.format(input_path))
    # efake cuts
    self.eventLoop.hfake_cuts = True


#*************************************************************************************
#** muR and muF and pdf
#*************************************************************************************

class Sample_Wt_muR_muF(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self, sampleName, index):
    self.name = sampleName
    self.index = index
    # call the inherited constructor
    EventLoop.__init__(self, self.name)
    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_singletop_Wt_inclusive_DR*.root'.format(input_path))
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.use_muR_muF_pdf = True
    self.eventLoop.mc_weight_index  = index
    self.eventLoop.event_norm_index = index


class Sample_Wty_muR_muF(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self, sampleName, index):
    self.name = sampleName
    self.index = index
    # call the inherited constructor
    EventLoop.__init__(self, self.name)
    # add the data samples into the event loop
    EventLoop.addSamples(self, '{}/mc16*_TOPQ1_Wty_nominal*.root'.format(input_path))
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.use_muR_muF_pdf = True
    self.eventLoop.mc_weight_index  = index
    self.eventLoop.event_norm_index = index

class Sample_tt_muR_muF(EventLoop):
  # """
  #	event loop over the data samples
  # """
  def __init__(self, sampleName, index):
    self.name = sampleName
    self.index = index
    # call the inherited constructor
    EventLoop.__init__(self, self.name)
    ## ttbar
    EventLoop.addSamples(self, "{}/mc16*_TOPQ1_ttbar_FS*.root".format(input_path))
    # add the data samples into the event loop
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.use_muR_muF_pdf = True
    self.eventLoop.mc_weight_index  = index
    self.eventLoop.event_norm_index = index

class Sample_tty_prod_muR_muF(EventLoop):
  def __init__(self, sampleName, index):
    self.name = sampleName
    self.index = index
    # call the inherited constructor
    EventLoop.__init__(self, self.name)
    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod504554.*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma_*NLO_prod504554.*.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_NLO_prod= True
    self.eventLoop.use_muR_muF_pdf = True
    self.eventLoop.mc_weight_index  = index
    self.eventLoop.event_norm_index = index

class Sample_tty_dec_muR_muF(EventLoop):
  def __init__(self, sampleName, index):
    self.name = sampleName
    self.index = index
    # call the inherited constructor
    EventLoop.__init__(self, self.name)
    # add the data samples into the event loop
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma*_LO_dec*500800.*.root'.format(input_path))
    EventLoop.addSamples(self,'{}/mc16*_TOPQ1_ttgamma*_LO_dec*500800.*.root'.format(input_path_particle), only_particlelevel = True)
    # create migration matrix for this
    EventLoop.set_execute_particle(self)
    self.eventLoop.nominal_photon_cuts = True
    self.eventLoop.sample_tty_LO_dec= True
    self.eventLoop.use_muR_muF_pdf = True
    self.eventLoop.mc_weight_index  = index
    self.eventLoop.event_norm_index = index


