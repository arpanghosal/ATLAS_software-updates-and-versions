#!/usr/bin/env python
import os
# Adds the current directory to the Python path; the run directory
import sys 
sys.path.append('')


import sys
sys.path.append(os.getcwd())
from config import *

from ROOT import gSystem, TH1, TStopwatch
from ROOT import gSystem
cpp_lib = runMe["cpp_lib"] 
gSystem.Load(cpp_lib)
TH1.AddDirectory(False)
from getInfoFromRootFile import *
from Samples import *
from Algorithms import *


from Jobs import Jobs

### weight syst with vectors
syst_weight_vecs={}
syst_weight_vecs["weight_bTagSF_DL1r_Continuous_eigenvars_B_up"] = 45
syst_weight_vecs["weight_bTagSF_DL1r_Continuous_eigenvars_C_up"] = 20
syst_weight_vecs["weight_bTagSF_DL1r_Continuous_eigenvars_Light_up"] = 20
syst_weight_vecs["weight_bTagSF_DL1r_Continuous_eigenvars_B_down"] = 45
syst_weight_vecs["weight_bTagSF_DL1r_Continuous_eigenvars_C_down"] = 20
syst_weight_vecs["weight_bTagSF_DL1r_Continuous_eigenvars_Light_down"] = 20

#syst_weight_vecs["weight_bTagSF_DL1r_85_eigenvars_B_up"] = 9
#syst_weight_vecs["weight_bTagSF_DL1r_85_eigenvars_C_up"] = 4
#syst_weight_vecs["weight_bTagSF_DL1r_85_eigenvars_Light_up"] = 4
#syst_weight_vecs["weight_bTagSF_DL1r_85_eigenvars_B_down"] = 9
#syst_weight_vecs["weight_bTagSF_DL1r_85_eigenvars_C_down"] = 4
#syst_weight_vecs["weight_bTagSF_DL1r_85_eigenvars_Light_down"] = 4

syst_weight_vecs["weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP"] = 24
syst_weight_vecs["weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN"] = 24
syst_weight_vecs["weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP"] = 32
syst_weight_vecs["weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN"] = 32 
syst_weight_vecs["weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP"] = 17
syst_weight_vecs["weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN"] = 17

def is_weight_syst(check_syst, syst_list):
  found = False
  for syst in syst_list:
    if check_syst in syst:
      found = True
  return found

def ends_with_number(syst):
  if syst[-1].isdigit():
    return True
  else:
    return False

def extract_number_from_string(string):
  # Split the string on underscores
  parts = string.split("_")
  # Get the last part of the string
  last_part = parts[-1]
  # Check if the last part is a number
  if last_part.isdigit():
    # If it is a number, return it as an integer
    return int(last_part)
  else:
    # If it is not a number, return None
    return None

def remove_last_underscore(s):
    parts = s.rsplit('_', 1)
    if len(parts) > 1:
        return parts[0]
    return s


class Run:

  def __init__(self):
    #>>>>>>>>>>>>> Configurations <<<<<<<<<<<<<<<<<<<
    self.input_file_for_reading_tree = runMe["input_file_for_reading_tree"]
    self.output_path = runMe["output_path"]
    #>>>>>>>>>>>>> Configurations <<<<<<<<<<<<<<<<<
    self.do_nominal = runMe["do_nominal"] 
    self.do_systematics = runMe["do_systematics"] 
    self.do_exp_obj_systematics = runMe["do_exp_obj_systematics"] 
    self.do_modelling_systematics = runMe["do_modelling_systematics"] 
    self.not_run_done_obj_syst =  False # if false, it will run the leftover syst then the list below
    self.run_muR_muF_pdf_samples =  runMe["run_muR_muF_pdf_samples"]#***IMPORTANT its better to submit these jobs locally, because we can run 50 jobs in parallel

    """Run following list of syst
    """
    self.run_systs = runMe["run_systs"]

    self.run_leftover_syst = runMe["run_leftover_syst"]
    if(self.run_leftover_syst):
      self.skip_branch_till = runMe["skip_branch_till"]
    
    #>>>>>>>>>>> Where to submit <<<<<<<<<<<<<<<<<<<
    self.submit_local = runMe["submit_local"] 
    self.submit_condor = runMe["submit_condor"] 


#>>>>>>>>>>>>> setup the workflow of the job  <<<<<<<<<<<<<<<<<<<

  def submit_job(eventLoops, tree):
    jobs = Jobs(eventLoops, tree)
    jobs.setFlag_isParticleNominalLoop()
    jobs.execute()

  def run_muR_muF_pdf(self):
    #tWy_scale_name = ["tWy_muR_up", "tWy_muR_down", "tWy_muF_up", "tWy_muF_down"]
    #tWy_scale_index = [77,134,66,56]

    #tW_scale_name = ["tW_muR_up", "tW_muR_down", "tW_muF_up", "tW_muF_down"]
    #tW_scale_index = [3,4,1,2]

    
    #tt_scale_name = ["tt_muR_up", "tt_muR_down", "tt_muF_up", "tt_muF_down", "tt_var3c_up", "tt_var3c_down"]
    #tt_scale_index = [3,4,1,2, 193, 194]
    
    ttyy_prod_scale_name = ["ttyy_prod_muR_up", "ttyy_prod_muR_down", "ttyy_prod_muF_up", "ttyy_prod_muF_down", "ttyy_prod_muR_muF_up", "ttyy_prod_muR_muF_down", "ttyy_prod_muR_05_muF_2", "ttyy_prod_muR_2_muF_05", "ttyy_FSR_up", "ttyy_FSR_down", "ttyy_var3c_up", "ttyy_var3c_down" ]
    ttyy_prod_scale_index = [108,53,86,75,119,1,64,97, 146,147, 141,142]
    #tty_prod_scale_name = ["tty_prod_muR_up", "tty_prod_muR_down", "tty_prod_muF_up", "tty_prod_muF_down"]
    #tty_prod_scale_index = [108,53,86,75]
    #tty_prod_scale_name =  ["tty_prod_muR_muF_up", "tty_prod_muR_muF_down","tty_prod_muR_05_muF_2", "tty_prod_muR_2_muF_05"]
    #tty_prod_scale_index = [119,1,64,97]


    
    #tty_dec_scale_name = ["tty_dec_muR_up", "tty_dec_muR_down", "tty_dec_muF_up", "tty_dec_muF_down", "tty_dec_muR_muF_up", "tty_dec_muR_muF_down", "tty_dec_muR_05_muF_2", "tty_dec_muR_2_muF_05", "tty_dec_var3c_up", "tty_dec_var3c_down"]
    #tty_dec_scale_index = [108,53,86,75,119,1,64,97,141,142]
    tty_dec_scale_name = ["tty_dec_muR_up", "tty_dec_muR_down", "tty_dec_muF_up", "tty_dec_muF_down", "tty_dec_var3c_up", "tty_dec_var3c_down"]
    tty_dec_scale_index = [108,53,86,75, 141, 142]
    #tty_dec_scale_name = ["tty_dec_fsr_up", "tty_dec_fsr_down"]
    #tty_dec_scale_index = [146,147]


    
    ttyy_prod_pdf_name = ["ttyy_prod_PDF4LHC_0", "ttyy_prod_PDF4LHC_1", "ttyy_prod_PDF4LHC_2", "ttyy_prod_PDF4LHC_3", "ttyy_prod_PDF4LHC_4", "ttyy_prod_PDF4LHC_5", "ttyy_prod_PDF4LHC_6", "ttyy_prod_PDF4LHC_7", "ttyy_prod_PDF4LHC_8", "ttyy_prod_PDF4LHC_9", "ttyy_prod_PDF4LHC_10", "ttyy_prod_PDF4LHC_11", "ttyy_prod_PDF4LHC_12", "ttyy_prod_PDF4LHC_13", "ttyy_prod_PDF4LHC_14", "ttyy_prod_PDF4LHC_15", "ttyy_prod_PDF4LHC_16", "ttyy_prod_PDF4LHC_17", "ttyy_prod_PDF4LHC_18", "ttyy_prod_PDF4LHC_19", "ttyy_prod_PDF4LHC_20", "ttyy_prod_PDF4LHC_21", "ttyy_prod_PDF4LHC_22", "ttyy_prod_PDF4LHC_23", "ttyy_prod_PDF4LHC_24", "ttyy_prod_PDF4LHC_25", "ttyy_prod_PDF4LHC_26", "ttyy_prod_PDF4LHC_27", "ttyy_prod_PDF4LHC_28", "ttyy_prod_PDF4LHC_29", "ttyy_prod_PDF4LHC_30"]
    ttyy_prod_pdf_index = [14,15,16,17,18,19,20,21,22,23,25,26,27,28,29,30,31,32,33,34,36,37,38,39,40,41,42,43,44,45,47]
    
    tty_dec_pdf_name = ["tty_dec_PDF4LHC_0", "tty_dec_PDF4LHC_1", "tty_dec_PDF4LHC_2", "tty_dec_PDF4LHC_3", "tty_dec_PDF4LHC_4", "tty_dec_PDF4LHC_5", "tty_dec_PDF4LHC_6", "tty_dec_PDF4LHC_7", "tty_dec_PDF4LHC_8", "tty_dec_PDF4LHC_9", "tty_dec_PDF4LHC_10", "tty_dec_PDF4LHC_11", "tty_dec_PDF4LHC_12", "tty_dec_PDF4LHC_13", "tty_dec_PDF4LHC_14", "tty_dec_PDF4LHC_15", "tty_dec_PDF4LHC_16", "tty_dec_PDF4LHC_17", "tty_dec_PDF4LHC_18", "tty_dec_PDF4LHC_19", "tty_dec_PDF4LHC_20", "tty_dec_PDF4LHC_21", "tty_dec_PDF4LHC_22", "tty_dec_PDF4LHC_23", "tty_dec_PDF4LHC_24", "tty_dec_PDF4LHC_25", "tty_dec_PDF4LHC_26", "tty_dec_PDF4LHC_27", "tty_dec_PDF4LHC_28", "tty_dec_PDF4LHC_29", "tty_dec_PDF4LHC_30"]
    tty_dec_pdf_index = [14,15,16,17,18,19,20,21,22,23,25,26,27,28,29,30,31,32,33,34,36,37,38,39,40,41,42,43,44,45,47]
  
  # now we can create instance of the class EventLoop
    eventLoops = []
    ##eventLoops += [ Sample_tty_prod_muR_muF(tty_prod_pdf_name[0], 0)]
    #for index in range(0, len(tWy_scale_index)):
    #  eventLoops += [ Sample_Wty_muR_muF(tWy_scale_name[index], tWy_scale_index[index])] # create object looping over for loop

    #for index in range(0, len(tW_scale_index)):
    #  eventLoops += [ Sample_Wt_muR_muF(tW_scale_name[index], tW_scale_index[index])] # create object looping over for loop
    
    #for index in range(0, len(tt_scale_index)):
    #  eventLoops += [ Sample_tt_muR_muF(tt_scale_name[index], tt_scale_index[index])] # create object looping over for loop
  
    for index in range(0, len(ttyy_prod_scale_index)):
      eventLoops += [ Sample_ttyy_prod_muR_muF(ttyy_prod_scale_name[index], ttyy_prod_scale_index[index])] # create object looping over for loop
  
    #for index in range(0, len(tty_dec_scale_index)):
    #  eventLoops += [ Sample_tty_dec_muR_muF(tty_dec_scale_name[index], tty_dec_scale_index[index])] # create object looping over for loop
  
    for index in range(0, len(ttyy_prod_pdf_index)):
      eventLoops += [ Sample_ttyy_prod_muR_muF(ttyy_prod_pdf_name[index], ttyy_prod_pdf_index[index])] # create object looping over for loop
  
    #for index in range(0, len(tty_dec_pdf_index)):
    #  eventLoops += [ Sample_tty_dec_muR_muF(tty_dec_pdf_name[index], tty_dec_pdf_index[index])] # create object looping over for loop
  
    # create algorithm
    #from Algorithms import *
    for eventLoop in eventLoops:
      algs = []
      #algs += [ Nominal_Binning() ]
      algs += [ Fine_Binning() ]
      #algs += [ UnfoldingInputHistograms() ]
      # add the algorithm into the event loop
      eventLoop.addAlgorithms( algs )
    
    # get list of elements which are in exp_obj_syst_list but not in list_of_done_obj_syst; this is needed because previously I hardcoded the systematics and I run only over those systematics.Now I need to run over the additional systematics which got added because of new lepton definition.
    # execute parallel jobs
    timer = TStopwatch()
    
    # Parallelizing using Pool.apply()
    import multiprocessing as mp
    pool = mp.Pool(mp.cpu_count())
  
    if(self.run_muR_muF_pdf_samples):
      jobs = Jobs(eventLoops, "nominal",self.output_path) # set output pat also here
      jobs.setFlag_isParticleNominalLoop()
      jobs.set_tree_name("nominal")
      jobs.create_executable()
      if self.submit_local: jobs.execute()
      if self.submit_condor: jobs.execute_in_condor()
  
    timer.Stop()
    print ("The processing took {} s".format(timer.RealTime()))
  
  
  #------------------------------------------------------------------------------------------
  def run(self):
    # now we can create instance of the class EventLoop
    #from Samples import *
    eventLoops = []
    if not self.do_modelling_systematics:
      eventLoops += [ Samplettyy() ]
      eventLoops += [ Samplettyy_H7() ]
      #eventLoops += [ Sampledata() ]
      #eventLoops += [ Sampletty() ] # tty nominal
      #eventLoops += [ Sampletty_nominal_H7() ]
      #eventLoops += [ Sampletty_prod() ]
      #eventLoops += [ Sampletty_EFT() ]
      #eventLoops += [ Sampletty_dec() ]

      ##eventLoops += [ SampleEfake() ]
      ##eventLoops += [ SampleHfake() ]
      #eventLoops += [ SampleEfake_tty_NLO_prod() ]
      #eventLoops += [ SampleEfake_tty_LO_dec()]
      ###eventLoops += [ SampleEfake_tty()] # for tty nominal sample
      #eventLoops += [ SampleEfake_wjets()]
      #eventLoops += [ SampleEfake_wgamma()]
      #eventLoops += [ SampleEfake_zjets()]
      #eventLoops += [ SampleEfake_zgamma()]
      #eventLoops += [ SampleEfake_ttbar()]
      #eventLoops += [ SampleEfake_diboson()]
      #eventLoops += [ SampleEfake_ttv()]
      #eventLoops += [ SampleEfake_singletop()]
      #eventLoops += [ SampleEfake_wt_inclusive()]
      #eventLoops += [ SampleEfake_wty()]
  
      #eventLoops += [ SampleHfake_tty_NLO_prod() ]
      #eventLoops += [ SampleHfake_tty_LO_dec()]
      ##eventLoops += [ SampleHfake_tty()] # for tty nominal sample
      #eventLoops += [ SampleHfake_wjets()]
      #eventLoops += [ SampleHfake_wgamma()]
      #eventLoops += [ SampleHfake_zjets()]
      #eventLoops += [ SampleHfake_zgamma()]
      #eventLoops += [ SampleHfake_ttbar()]
      #eventLoops += [ SampleHfake_diboson()]
      #eventLoops += [ SampleHfake_ttv()]
      #eventLoops += [ SampleHfake_singletop()]
      #eventLoops += [ SampleHfake_wt_inclusive()]
      #eventLoops += [ SampleHfake_wty()]
  
      #eventLoops += [ SamplePromptY_wjets() ]
      #eventLoops += [ SamplePromptY_wgamma() ]
      #eventLoops += [ SamplePromptY_zjets() ]
      #eventLoops += [ SamplePromptY_zgamma() ]
      #eventLoops += [ SamplePromptY_ttbar() ]
      #eventLoops += [ SamplePromptY_diboson() ]
      #eventLoops += [ SamplePromptY_ttv() ]
      #eventLoops += [ SamplePromptY_ttZ() ]
      #eventLoops += [ SamplePromptY_ttW() ]
      #eventLoops += [ SamplePromptY_wty()]
      #eventLoops += [ SamplePromptY_wt_inclusive()]
      #eventLoops += [ SamplePromptY_singletop() ]
      #eventLoops += [ SamplePromptY_singletop_schan() ]
      #eventLoops += [ SamplePromptY_singletop_tchan() ]
  
    if self.do_modelling_systematics:
      self.do_nominal = True
      self.do_systematics = False
      self.do_exp_obj_systematics = False
      #eventLoops += [ Sampletty_prod_H7() ]
      #eventLoops += [ Sampletty_prod_var3cUp() ]
      #eventLoops += [ Sampletty_prod_var3cDown() ]
      #eventLoops += [ Sampletty_dec_H7() ]
      #eventLoops += [ SampleWt_inclusive_DS() ]
      #eventLoops += [ SampleWt_inclusive_Madgraph() ]
      #eventLoops += [ SampleWty_H7() ]
      #eventLoops += [ SamplePromptY_ttbar_hdamp_var() ]
      #eventLoops += [ SamplePromptY_ttbar_aMC() ]
      #eventLoops += [ SamplePromptY_ttbar_pt_hard() ]
      #eventLoops += [ SamplePromptY_ttbar_H7() ]
      #eventLoops += [SampleEfake_tty_prod_var3cUp() ]
      #eventLoops += [SampleEfake_tty_prod_var3cDown() ]
      #eventLoops += [SampleEfake_tty_prod_H7() ]
      #eventLoops += [SampleEfake_tty_dec_H7() ]
      #eventLoops += [SampleEfake_ttbar_aMC() ]
      #eventLoops += [SampleEfake_ttbar_pt_hard() ]
      #eventLoops += [SampleEfake_ttbar_H7() ]
      #eventLoops += [SampleEfake_hadamp_var() ]
      #eventLoops += [SampleEfake_Wty_H7() ]
      #eventLoops += [SamplePromptY_wt_inclusive_H7() ]
      #eventLoops += [SampleHfake_tty_prod_var3cUp() ]
      #eventLoops += [SampleHfake_tty_prod_var3cDown() ]
      #eventLoops += [SampleHfake_tty_prod_H7() ]
      #eventLoops += [SampleHfake_tty_dec_H7() ]
      #eventLoops += [ SamplePromptY_ttbar_AFII()]
   
    # create algorithm
    #from Algorithms import *
    for eventLoop in eventLoops:
      algs = []
      #algs += [ Nominal_Binning() ]
      algs += [ Fine_Binning() ]
      #algs += [ UnfoldingInputHistograms() ]
      # add the algorithm into the event loop
      eventLoop.addAlgorithms( algs )
    
    # get list of trees
    obj = ReadFromRootFile(self.input_file_for_reading_tree)
    tree_list = obj.get_list_of_trees() # list containing tree names
    # get list of experimental object systematics from the nominal tree
    exp_obj_syst_list = obj.get_list_of_uncer_from_nominal()
    if(debug):
      for list in exp_obj_syst_list:
        print("{}\n".format(list))
    list_of_done_obj_syst = []
    
  
    list_of_obj_syst_left =[]
   
    # get list of elements which are in exp_obj_syst_list but not in list_of_done_obj_syst; this is needed because previously I hardcoded the systematics and I run only over those systematics.Now I need to run over the additional systematics which got added because of new lepton definition.
    # execute parallel jobs
    timer = TStopwatch()
    
    #trees_left_processing=["MUON_SAGITTA_RESBIAS__1down", "MUON_SAGITTA_RESBIAS__1up","MUON_SAGITTA_RHO__1down", "MUON_SAGITTA_RHO__1up","MUON_SCALE__1down", "MUON_SCALE__1up", "nominal"]
    
    # Parallelizing using Pool.apply()
    import multiprocessing as mp
    pool = mp.Pool(mp.cpu_count())
    
    """ If list of systematics specified, then run only those systs
    """
    if len(self.run_systs)!=0:
      for syst in self.run_systs:
        is_syst_weight_syst_with_vecs= ends_with_number(syst) # if the syst contains number at the end then this is a weight syst with vec indices
        is_syst_weight_syst= is_weight_syst(syst,exp_obj_syst_list) # if the syst contains number at the end then this is a weight syst with vec indices
        if (is_syst_weight_syst and is_syst_weight_syst_with_vecs):
          syst_vec_index = extract_number_from_string(syst)
          syst_modified = remove_last_underscore(syst) # remove the last underscore containing the index
          jobs = Jobs(eventLoops, syst_modified, self.output_path) # set output path also here; passing branch also here this will create folder path
          jobs.setFlag_isParticleNominalLoop()
          jobs.set_use_event_weight_index(syst_modified, syst_vec_index)
          jobs.set_tree_name("nominal")
          jobs.create_executable()
          if self.submit_local: jobs.execute()
          if self.submit_condor: jobs.execute_in_condor()
        elif (is_syst_weight_syst ):
          jobs = Jobs(eventLoops, syst, self.output_path) # set output path also here; passing branch also here this will create folder path
          jobs.setFlag_isParticleNominalLoop()
          jobs.set_tree_name("nominal")
          jobs.set_use_event_weight(syst)
          jobs.create_executable()
          if self.submit_local: jobs.execute()
          if self.submit_condor: jobs.execute_in_condor()
        else:
          jobs = Jobs(eventLoops, syst, self.output_path) # set output path also here; passing branch also here this will create folder path
          jobs.setFlag_isParticleNominalLoop()
          jobs.set_tree_name(syst)
          jobs.create_executable()
          if self.submit_local: jobs.execute()
          if self.submit_condor: jobs.execute_in_condor()
    else:
      if(self.do_systematics):
        skip_branch = True 
        #results = [pool.apply(submit_job, args=(eventLoops, tree)) for tree in tree_list]
        #pool.close()
        previous_tree_name = ""
        for tree in tree_list:
          if(previous_tree_name == tree): continue
          # if tree in trees_left_processing:
          if(self.run_leftover_syst and (tree == self.skip_branch_till)):
            skip_branch = False 
          if(self.run_leftover_syst and skip_branch): continue

          jobs = Jobs(eventLoops, tree, self.output_path) # set output path also here
          jobs.setFlag_isParticleNominalLoop()
          jobs.set_tree_name(tree)
          jobs.create_executable()
          if self.submit_local: jobs.execute()
          if self.submit_condor: jobs.execute_in_condor()
          previous_tree_name = tree
  
      if(self.do_systematics) : self.do_nominal = False # nominal was taken care of with self.do_systematics; because tree_list contains nominal. this is better because it automatically reads the tree name with namecycle
      if(self.do_nominal):
        jobs = Jobs(eventLoops, "nominal",self.output_path) # set output pat also here
        jobs.setFlag_isParticleNominalLoop()
        jobs.set_tree_name("nominal")
        jobs.create_executable()
        if self.submit_local: jobs.execute()
        if self.submit_condor: jobs.execute_in_condor()
  
      ## for experimental obj systematics
      if(self.do_exp_obj_systematics):
        skip_branch = True 
        for branch in exp_obj_syst_list: #USE THIS IS GERNARALLY
          if(debug): print("{}\n".format(branch))
          if any(branch in syst for syst in syst_weight_vecs): # running for weights with vector weights
            for index_ in range(0, syst_weight_vecs[branch]): # syst_weight_vec: key= branch name; we are looping over values which is index
              # ******** skip branch logic here FIXME remove this hardcoding **********
              if(self.run_leftover_syst and ((branch+"_{}".format(index_)) == self.skip_branch_till)):
                skip_branch = False 
              if(self.run_leftover_syst and skip_branch): continue
              # ***********************************************************************

              jobs = Jobs(eventLoops, branch, self.output_path) # set output path also here; passing branch also here this will create folder path
              jobs.setFlag_isParticleNominalLoop()
              jobs.set_use_event_weight_index(branch, index_)
              jobs.set_tree_name("nominal")
              jobs.create_executable()
              if self.submit_local: jobs.execute()
              if self.submit_condor: jobs.execute_in_condor()
          else:
            # if tree in trees_left_processing:
            # ******** skip branch logic here FIXME the below logic doesn't really work; fix it next time **********
            if(self.run_leftover_syst and (branch == self.skip_branch_till)):
              skip_branch = False 
            if(self.run_leftover_syst and skip_branch): continue
            # ***********************************************************************
            jobs = Jobs(eventLoops, branch, self.output_path) # set output path also here; passing branch also here this will create folder path
            jobs.setFlag_isParticleNominalLoop()
            jobs.set_use_event_weight(branch)
            jobs.set_tree_name("nominal")
            jobs.create_executable()
            if self.submit_local: jobs.execute()
            if self.submit_condor: jobs.execute_in_condor()

  
    timer.Stop()
    print ("The processing took {} s".format(timer.RealTime()))


if __name__=='__main__':
  obj = Run()
  # FIXME fix the below implementation 
  if(obj.do_systematics or obj.do_nominal or obj.do_exp_obj_systematics):
    Jobs.configure_submit_job_nom_exp_syst = True
    obj.run() # this only misses muR, muF, pdf variation
  # when running over modelling systematics we should only turn on do_nominal and turn off do_systematics option
  if(obj.do_modelling_systematics):
    Jobs.configure_submit_job_model_syst = True
    obj.run()
  if(obj.run_muR_muF_pdf_samples):
    Jobs.configure_sample_muR_muF_pdf = True
    Jobs.configure_submit_job_muR_muF_syst = True
    obj.run_muR_muF_pdf()
