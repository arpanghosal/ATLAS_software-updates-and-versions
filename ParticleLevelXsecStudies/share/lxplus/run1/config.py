"""@
Config.py module contains all the configuration options for this pakcage
"""
    
runMe = {
    #this is the input path to the mini-ntuple",
    "input_file_for_reading_tree": "~/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/fit_v12_ljets_injected/mc16e_TOPQ1_singletop_tchan410659.1.root",
    # path to the build/libAnalysis.so,
    "cpp_lib":"../build/libAnalysis.so",
    #output path, where you want to save your histogram files,
    "output_path": "/eos/home-b/bmondal/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v11_v2/tty_CR/",
    #whether to run over systematics"""
    "do_systematics": False,
    # whether to run over nominal only"""
    "do_nominal":  True,
    #Whether to run over weight systematics"""
    "do_exp_obj_systematics":  False,
    #whether to run over modelling systematics"""
    "do_modelling_systematics" : False,
    #run for creating scale and pdf systematics"""
    "run_muR_muF_pdf_samples": False,
    # submit local"""
    "submit_local" : True,
    #submit to HTCondor"""
    "submit_condor" : False,
    "run_systs" : [
#"MET_SoftTrk_ResoPara_9999",
#"MET_SoftTrk_ResoPerp_9999",
#"JET_PunchThrough_AFII__1up_9999",
#"JET_PunchThrough_AFII__1down_9999",
#"JET_JER_DataVsMC_AFII__1up_PseudoData_9999",
#"JET_JER_DataVsMC_AFII__1down_PseudoData_9999",
#"JET_RelativeNonClosure_AFII__1up_9999",
#"JET_RelativeNonClosure_AFII__1down_9999"
],
    "run_leftover_syst" : False,
    "skip_branch_till": "weight_bTagSF_DL1r_Continuous_eigenvars_Light_down_18"
}
EventLoop_config = {
   #"output_name_extension":"uncalib_bjet_x0.5",
   "output_name_extension":"",
}
# ToDo, fix this stupid implementation later
Run_dir = "run1"
if(runMe["submit_condor"]): Run_dir = "run1"

Samples = {
    "input_path": "/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/fit_v12_ljets_*jets_inject/",
    #"input_path_signal": "/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/Reco/",
    "input_path_particle": "/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/Particle/",
    #"input_path_tty_dec": "/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/Reco/",
    #"input_path_muR_muF_pdf":"/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/fit_v12_ljets_injected/", # we don't have signal modelling samples ready yet 
    #"input_path_zgamma_wgamma":"/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/fit_v12_ljets_injected/"
}



Log = {
    "log":0
}

Job = {
    "CR_tty_prod": True,
    "CR_tty_dec": False,
    "CR_fakes": False,
    "CR_gamma": False,
    "dry": False,
    "submit_tty_prod": True,
    "submit_others": False 
}
