"""@
Config.py module contains all the configuration options for this pakcage
"""
    
runMe = {
    #this is the input path to the mini-ntuple",
    "input_file_for_reading_tree": "../share/for_getting_tree_list/mc16e_TOPQ1_diboson363356.1.root",
    # path to the build/libAnalysis.so,
    "cpp_lib":"../build/libAnalysis.so",
    #output path, where you want to save your histogram files,
    "output_path": "/home/g051663/BD_updated_folder/ljet_analysis/run5_phSizeCheckBeforeCuts/",
    #whether to run over systematics"""
    "do_systematics": False,
    # whether to run over nominal only"""
    "do_nominal":  True,                                   # for ttyy Py8 nominal and H7
    #Whether to run over weight systematics"""
    "do_exp_obj_systematics":  False,
    #whether to run over modelling systematics"""
    "do_modelling_systematics" : False,
    #run for creating scale and pdf systematics"""
    "run_muR_muF_pdf_samples": False,                     # make nominal and modelling false 
    # submit local"""
    "submit_local" : True,
    #submit to HTCondor"""
    "submit_condor" : False,
    "run_systs" : [],
    "run_leftover_syst" : False,
    "skip_branch_till": ""
}
EventLoop_config = {
   "output_name_extension":"",
}
# ToDo, fix this stupid implementation later
Run_dir = "run5_phSizeCheckBeforeCuts"
if(runMe["submit_condor"]): Run_dir = "run5_phSizeCheckBeforeCuts"

Samples = {
    "input_path": "/home/g051663/workspace/Py8_ttyy/particle_mini_nosys",
    #"input_path_particle": "/home/g051663/workspace/Py8_ttyy/mini/", # for 2->7
    "input_path_particle": "/home/g051663/workspace/Py8_ttyy/particle_mini_nosys",
}



Log = {
    "log":0
}

Job = {
    "CR_tty_prod": False,
    "CR_tty_dec": False,
    "CR_fakes": False,
    "CR_gamma": False,
    "dry": False,
    "submit_tty_prod": False,
    "submit_others": True
}
