from ROOT import EventLoop as EventLoopCpp
from ROOT import TFile
from ROOT import TH1D, TH2D
import os
import subprocess
from log import *
# Adds the current directory to the Python path; adding run directory
import sys
sys.path.append(os.getcwd())
from config import *

def calculate_response_matrix(reco_hist, truth_hist, migration_hist):
  log_s(3,"INFO", "entering calculate_response_matrix()")
  response_matrix = migration_hist.Clone()
  N_R = reco_hist.GetNbinsX()
  N_T = truth_hist.GetNbinsX()
  N_mig_R = migration_hist.GetNbinsX()
  N_mig_T = migration_hist.GetNbinsY()
  dumTcontent = -1.e6
  rbin_total = 0
  res_value = [[0 for x in range(1000)] for y in range(1000)]
  res_error= [[0 for x in range(1000)] for y in range(1000)]

  if((N_R != N_T) or N_R==0):
    print("Unequal/empty truth and/or reco")

  '''response matrix calculation...'''
  for bin_r in range(1, N_R+1):
    rbin_total = 0.
    for bin_t in range(1, N_T+1):
      rbin_total += migration_hist.GetBinContent(bin_r, bin_t)
    for bin_t in range(1, N_T+1):
      dumTcontent = truth_hist.GetBinContent(bin_t)
      if not (rbin_total==0 or dumTcontent == 0):
        res_value[bin_r-1][bin_t-1] = 1.*(migration_hist.GetBinContent(bin_r, bin_t))*((reco_hist.GetBinContent(bin_r))/(dumTcontent * rbin_total))
        res_error[bin_r-1][bin_t-1] = 1.*(migration_hist.GetBinError(bin_r, bin_t))*((reco_hist.GetBinContent(bin_r))/(dumTcontent * rbin_total))
      response_matrix.SetBinContent(bin_r, bin_t, res_value[bin_r-1][bin_t-1])
      response_matrix.SetBinError(bin_r, bin_t, res_error[bin_r-1][bin_t-1])

  log_s(3,"INFO", "exiting calculate_response_matrix()")
  return response_matrix

class EventLoop(object):
  """ Wrapper around the c++ class event loop
  """

  def __init__(self, name):  # initialize event loop with name and treename
    log_s(3,"INFO", "entering EventLoop::__init__()")
    # set the event loop name
    self.name = name

    # now we can create instance of the c++ class EventLoop
    self.eventLoop = EventLoopCpp()

    # set the tree name attribute
    self.eventLoop.treeName = ""

    # keep the list of python Algorithm class instances
    self.algs = []

    # sample meta-data
    self.isMC = True

    # update the root file with new TDirectory of histogram
    self.update_rootfile = False

    self.is_reco_nominal_matched_loop = False

    # flag for whether to execute particle level and also calcualte response matrix or not
    self.execute_particle = False

    # set which event weight to use. this is used because there are some object systematic
    self.eventLoop.objectSysInWeight = ""
    self.eventLoop.objectSysInWeight_index = 9999


    log_s(3,"INFO", "exiting EventLoop::__init__()")

  ## set which weight to use for event weight. as there are many obj syst branches like weight_pileup_UP/DOWN ...
  def set_eventweight_with_objsyst(self, object_syst):
    log_s(3,"INFO", "EventLoop::set_eventweight_with_objsyst: {}".format(object_syst))
    self.eventLoop.objectSysInWeight = object_syst

  def set_eventweight_with_objsyst_index(self, object_syst, index):
    self.eventLoop.objectSysInWeight = object_syst
    self.eventLoop.objectSysInWeight_index = index 


  '''
  should we use particle level; also calculate migration matrix
  '''
  def set_execute_particle(self):
    log_s(3,"INFO", "EventLoop::set_execute_particle: True")
    self.execute_particle = True

  def get_execute_particle(self):
    return self.execute_particle

  # add input files with wild card
  def addSamples(self, path, only_particlelevel = False):
    if not only_particlelevel:
      sample_list_arr = subprocess.Popen('ls {}'.format(path), shell=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT) # ls with the path
      for line in sample_list_arr.stdout.readlines():
        #print('adding {}'.format(line[:-1]))
        log_s(3,"INFO","result of ls with wildcards provided in sample")
        log_s(3,"INFO", "     : {}".format(line[:-1]))
        path_str = line[:-1]
        path_str_decoded = path_str.decode()
        self.eventLoop.inputFiles.push_back('{}'.format(path_str_decoded))
        #self.eventLoop.inputFiles.push_back('{}'.format(line[:-1]))
    if only_particlelevel:
      # set the variable m_particlelevel_file_provided_separately. which propagate the information to the EventLoop.cxx that the paritlcelevel files were provided separtely
      self.set_m_particlelevel_file_provided_separately()

      sample_list_arr = subprocess.Popen('ls {}'.format(path), shell=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT) # ls with the path
      for line in sample_list_arr.stdout.readlines():
        #print('adding {}'.format(line[:-1]))
        log_s(3,"INFO","result of ls with wildcards provided in sample")
        log_s(3,"INFO", "     : {}".format(line[:-1]))
        path_str = line[:-1]
        path_str_decoded = path_str.decode()
        self.eventLoop.inputFiles_particle.push_back('{}'.format(path_str_decoded))


  # set the variable m_particlelevel_file_provided_separately
  def set_m_particlelevel_file_provided_separately(self):
    self.eventLoop.m_particlelevel_file_provided_separately = True

  # set is_reco_nominal_matched_loop
  def set_is_reco_nominal_matched_loop(self, val):
    log_s(3,"INFO","set_is_reco_nominal_matched_loop(): {}".format(val))
    self.is_reco_nominal_matched_loop = val

  # set update_rootfile
  def set_update_rootfile(self, val):
    log_s(3,"INFO","set_update_rootfile(): {}".format(val))
    self.update_rootfile = val

  # set treename
  def setTreeName(self, tree):
    log_s(3,"INFO","setTreeName(): {}".format(tree))
    self.eventLoop.treeName = tree
  
  # NN region cut
  def use_CR_tty_prod(self):
    self.eventLoop.use_CR_tty_prod = True
  # NN region cut
  def use_CR_tty_dec(self):
    self.eventLoop.use_CR_tty_dec= True
  # NN region cut
  def use_CR_fakes(self):
    self.eventLoop.use_CR_fakes= True
  # NN region cut
  def use_CR_gamma(self):
    self.eventLoop.use_CR_gamma= True

  # configure 

  def addAlgorithm(self, algorithm):
    log_s(3,"INFO","entering EventLoop::addAlgorithm()")
    """ add an algorithm into this event loop
  """
    algorithm.setSumw2()
    self.algs += [algorithm]
    self.eventLoop.algorithms.push_back(algorithm.alg)
    log_s(3,"INFO","exiting EventLoop::addAlgorithm()")

  def addAlgorithms(self, algorithms):
    log_s(3,"INFO","entering EventLoop::addAlgorithms()")
    """ add multiple algorithms into this event loop
  """
    for alg in algorithms:
      self.addAlgorithm(alg)
    log_s(3,"INFO","exiting EventLoop::addAlgorithms()")

  def execute(self):
    log_s(3,"INFO","entering EventLoop::execute()")
    """ initialize and execute the event loop
  """
    # load sumOfWeights and initialize algorithms
    self.eventLoop.initialize()
    self.eventLoop.execute()
    log_s(3,"INFO","exiting EventLoop::execute()")

  def execute_nominal_particle(self):
    log_s(3,"INFO","entering EventLoop::execute_nominal_particle()")
    """ initialize and execute the event loop
  """
    # load sumOfWeights and initialize algorithms
    self.eventLoop.initialize_nominal_particle()
    self.eventLoop.execute_nominal_particle()
    log_s(3,"INFO","exiting EventLoop::execute_nominal_particle()")

  def save(self, tree, output_path): # tree name is used for creating foldername
    log_s(3,"INFO","entering EventLoop::save(tree,output_path)")
    # create folder name with path also
    save_path = output_path +"/"+ tree
    if not os.path.exists(save_path):
      os.makedirs(save_path)
    # save everything into the ROOT file.
    if not self.update_rootfile:
      #f = TFile.Open("histograms.{}.{}.root".format(prefix, self.name), "recreate")
      for alg in self.algs:
        print("creating file {}/histograms.{}.{}.root".format(save_path, self.name, alg.name), "recreate")
        if not(EventLoop_config["output_name_extension"] == ""):
          f = TFile("{}/histograms.{}.{}_{}.root".format(save_path, self.name, alg.name,EventLoop_config["output_name_extension"]), "recreate")
        else:
          f = TFile("{}/histograms.{}.{}.root".format(save_path, self.name, alg.name), "recreate")
        f.cd()
        recodir = f.mkdir("Reco")
        recodir.cd()
        #alg.save(self.name)
        alg.save_rejecting_pattern(self.name, "_part_") # in Reco folder, we don't need empty hist with
        f.Close()

    if (not self.is_reco_nominal_matched_loop) and (self.eventLoop.treeName == "particleLevel"):
      for alg in self.algs:
        if not(EventLoop_config["output_name_extension"] == ""):
          f = TFile("{}/histograms.{}.{}_{}.root".format(save_path, self.name, alg.name,EventLoop_config["output_name_extension"]), "update")
        else:
          f = TFile("{}/histograms.{}.{}.root".format(save_path, self.name, alg.name), "update")

        f.cd()
        recodir = f.mkdir("particle")
        recodir.cd()
        #alg.save(self.name)
        alg.save_rejecting_pattern(self.name, "_reco_") # in particle folder, we don't need empty hist with reco
        f.Close()

    if self.is_reco_nominal_matched_loop:
      for alg in self.algs:
        if not(EventLoop_config["output_name_extension"] == ""):
          f = TFile("{}/histograms.{}.{}_{}.root".format(save_path, self.name, alg.name,EventLoop_config["output_name_extension"]), "update")
        else:
          f = TFile("{}/histograms.{}.{}.root".format(save_path, self.name, alg.name), "update")

        f.cd()
        #alg.save(self.name)
        alg.save_rejecting_pattern(self.name, "hist_") # outside of reco and particle, in the main Tdirectory only keep the migration matrices
        f.Close()
      ''' calculate response matrix'''
      for alg in self.algs:
        if not(EventLoop_config["output_name_extension"] == ""):
          file = TFile.Open("{}/histograms.{}.{}_{}.root".format(save_path, self.name, alg.name,EventLoop_config["output_name_extension"]), "update")
        else:
          file = TFile.Open("{}/histograms.{}.{}.root".format(save_path, self.name, alg.name), "update")
        # ph_pt
        reco_hist_pt = file.Get("Reco/hist_reco_ph_pt_full_weighted")
        truth_hist_pt = file.Get("particle/hist_part_ph_pt_full_weighted")
        migration_hist_pt = file.Get("h2_ph_pt_reco_part_full_weighted")
        response_matrix_pt = calculate_response_matrix(reco_hist_pt, truth_hist_pt, migration_hist_pt)
        response_matrix_pt.SetName("h2_response_matrix_ph_pt")
        response_matrix_pt.Write("h2_response_matrix_ph_pt")

        # ph_eta
        reco_hist_eta = file.Get("Reco/hist_reco_ph_eta_full_weighted")
        truth_hist_eta = file.Get("particle/hist_part_ph_eta_full_weighted")
        migration_hist_eta = file.Get("h2_ph_eta_reco_part_full_weighted")
        response_matrix_eta = calculate_response_matrix(reco_hist_eta, truth_hist_eta, migration_hist_eta)
        response_matrix_eta.SetName("h2_response_matrix_ph_eta")
        response_matrix_eta.Write("h2_response_matrix_ph_eta")
        # dryl1 
        reco_hist_dryl1 = file.Get("Reco/hist_reco_ph_drphl1_full_weighted")
        truth_hist_dryl1 = file.Get("particle/hist_part_ph_drphl1_full_weighted")
        migration_hist_dryl1 = file.Get("h2_ph_drphl1_reco_part_full_weighted")
        response_matrix_dryl1 = calculate_response_matrix(reco_hist_dryl1, truth_hist_dryl1, migration_hist_dryl1)
        response_matrix_dryl1.SetName("h2_response_matrix_ph_dryl1")
        response_matrix_dryl1.Write("h2_response_matrix_ph_dryl1")

        # drphb
        reco_hist_drphb = file.Get("Reco/hist_reco_drphb_full_weighted")
        truth_hist_drphb = file.Get("particle/hist_part_drphb_full_weighted")
        migration_hist_drphb = file.Get("h2_drphb_reco_part_full_weighted")
        response_matrix_drphb = calculate_response_matrix(reco_hist_drphb, truth_hist_drphb, migration_hist_drphb)
        response_matrix_drphb.SetName("h2_response_matrix_drphb")
        response_matrix_drphb.Write("h2_response_matrix_drphb")
        # drlj
        reco_hist_drlj = file.Get("Reco/hist_reco_drlj_full_weighted")
        truth_hist_drlj = file.Get("particle/hist_part_drlj_full_weighted")
        migration_hist_drlj = file.Get("h2_drlj_reco_part_full_weighted")
        response_matrix_drlj = calculate_response_matrix(reco_hist_drlj, truth_hist_drlj, migration_hist_drlj)
        response_matrix_drlj.SetName("h2_response_matrix_drlj")
        response_matrix_drlj.Write("h2_response_matrix_drlj")

        # ph_j1
        reco_hist_j1_pt = file.Get("Reco/hist_reco_j1_pt_full_weighted")
        truth_hist_j1_pt = file.Get("particle/hist_part_j1_pt_full_weighted")
        migration_hist_j1_pt = file.Get("h2_j1_pt_reco_part_full_weighted")
        response_matrix_j1_pt = calculate_response_matrix(reco_hist_j1_pt, truth_hist_j1_pt, migration_hist_j1_pt)
        response_matrix_j1_pt.SetName("h2_response_matrix_j1_pt")
        response_matrix_j1_pt.Write("h2_response_matrix_j1_pt")

        file.Close()
    log_s(3,"INFO","exiting EventLoop::save(tree,output_path)")

