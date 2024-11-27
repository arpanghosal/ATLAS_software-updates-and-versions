#!/usr/bin/env python

"""
 - This script checks through the root file and look for whether all the histogram is present in that file or not
 - If not present then it creates a .sh file to rerun those jobs
 - It also finds file in which there was problem during writing, meaning it gives null when opening using TFile

"""
import argparse
import os
import ROOT
debug = False 

def get_sample_name_index(string_): # take string AA_BB_CC_9999 and return AA_BB_CC and 9999
  print("{}".format(string_))
  splitted_string=string_.split("_")
  index_ = splitted_string[len(splitted_string)-1]
  temp_string = splitted_string[0]
  for i in range(1,(len(splitted_string)-1)):
    temp_string += "_"+splitted_string[i]
  print("{}     {}".format(temp_string,index_))
  return temp_string, index_


class FindImpurityInRootFile:
  def __init__(self, filepath):
    self.path = filepath
    self.key_list_tty_prod_sample = []
    self.key_list_other_sample = []
    self.corrupted_files = [] # list of corrupted files. checked during opening
    # key:folername values:list of files
    self.folders_n_files = {}
    self.get_folder_n_files()

  def get_list_in_ref_samples(self, refsample_path):
    tfile_tty = ROOT.TFile("{}/histograms.ttgamma_prod.Nominal_Binning.root".format(refsample_path))
    tfile_other = ROOT.TFile("{}/histograms.singletop.Nominal_Binning.root".format(refsample_path))
    for key in tfile_tty.GetListOfKeys():
      self.key_list_tty_prod_sample.append(key.GetName())
    for key in tfile_other.GetListOfKeys():
      self.key_list_other_sample.append(key.GetName()) 
    if(debug): print("printing list of keys in tty_sample {} \n".format(self.key_list_tty_prod_sample) )
    if(debug): print("printing list of keys in other_sample {} \n".format(self.key_list_other_sample) )

  # get "folder/files" in that folder
  def get_folder_n_files(self):
    # root prints: /Users/buddhadebmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v5/tty_CR/CategoryReduction_JET_EffectiveNP_Detector1__1up
    # /Users/buddhadebmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v5/tty_CR/CategoryReduction_JET_EffectiveNP_Detector1__1down
    #...
    for root, folder, files in os.walk(self.path):
      file_list = []
      for file in files:
        file_list.append(file)
      self.folders_n_files[root] = file_list # at the end i get total path to the folder (root) and the files inside the folder(file_lsit); storing this in a dict

  # returns list of keys in a root file
  def get_list_of_keys(self,file):
    key_list = [] 
    corrupted_files = []
    tfile = ROOT.TFile(file)
    if not (tfile.IsOpen()):
      corrupted_files.append(file) # if while opening the file, it returns null pointer, then add this to corrupted file listh
    for key in tfile.GetListOfKeys():
      key_list.append(key.GetName())
    return key_list, corrupted_files
  
  # return list of folder/files with mismatch to nominal key list (keys should present in a file)
  def impure_files(self, name_of_script):
    bash_script = open("{}".format(name_of_script), "w")
    bash_script.write("#!/usr/bin/env bash \n")
    for folder in self.folders_n_files:
      # split the key and get the syst name
      key_arr = folder.split("/")
      job_name_syst_part = key_arr[len(key_arr)-1] # this is the last path of the folder stirng

      match_list = ["ttgamma_dec","tty_prod", "ttgamma_nominal", "data"]
      for _file in self.folders_n_files[folder]:
        list_of_keys, corrupted_files = self.get_list_of_keys("{}/{}".format(folder, _file))
        if "ttgamma_prod" in _file:
          if(debug): print("----------- checking file {}/{} --- \n".format(folder, _file))
          if (set(list_of_keys) != set(self.key_list_tty_prod_sample) ):
            if(debug): print("corrupted file {} \n".format(_file))
            file_arr = _file.split(".")
            job_name_sample_part = file_arr[1]
            #bash_script.write("python job.{0}.{1}.py >> job.{0}.{1}.py.log \n".format(job_name_sample_part,job_name_syst_part))
            job_name_modified = job_name_sample_part.replace("ttgamma_prod", "singletop")
            job_name_syst_part_modified, index_ = get_sample_name_index(job_name_syst_part)
            bash_script.write("condor_submit job.{0}.{1}.{2}.py.{2}.sub >> tmp/job.{0}.{1}.{2}.py.{2}.log \n".format(job_name_modified,job_name_syst_part_modified, index_))
            # also write the corrupted files
            for file in corrupted_files:
              file_arr = file.split(".")
              job_name_sample_part = file_arr[1]
              # this is for local submission.
              #bash_script.write("python job.{0}.{1}.py >> job.{0}.{1}.py.log \n".format(job_name_modified,job_name_syst_part))
              # change the name to "singletop"; this is a weird nameing everywhere. FIXME
              job_name_modified = job_name_sample_part.replace("ttgamma_prod", "singletop")
              # this is for condor submission
              job_name_syst_part_modified, index_ = get_sample_name_index(job_name_syst_part)
              bash_script.write("condor_submit job.{0}.{1}.{2}.py.{2}.sub >> tmp/job.{0}.{1}.{2}.py.{2}.log \n".format(job_name_modified,job_name_syst_part_modified, index_))
 
        elif "tty_prod" in _file:
          if(debug): print("----------- checking file {}/{} --- \n".format(folder, _file))
          if (set(list_of_keys) != set(self.key_list_tty_prod_sample) ):
            if(debug): print("corrupted file {} \n".format(_file))
            file_arr = _file.split(".")
            job_name_sample_part = file_arr[1]
            job_name_modified = job_name_sample_part.replace("ttgamma_prod", "singletop")
            #bash_script.write("python job.{0}.{1}.py >> job.{0}.{1}.py.log \n".format(job_name_sample_part,job_name_syst_part))
            job_name_syst_part_modified, index_ = get_sample_name_index(job_name_syst_part)
            bash_script.write("condor_submit job.{0}.{1}.{2}.py.{2}.sub >> tmp/job.{0}.{1}.{2}.py.{2}.log \n".format(job_name_modified,job_name_syst_part_modified, index_))
            # also write the corrupted files
            for file in corrupted_files:
              file_arr = file.split(".")
              job_name_sample_part = file_arr[1]
              # this is for local submission.
              #bash_script.write("python job.{0}.{1}.py >> job.{0}.{1}.py.log \n".format(job_name_modified,job_name_syst_part))
              # change the name to "singletop"; this is a weird nameing everywhere. FIXME
              job_name_modified = job_name_sample_part.replace("ttgamma_prod", "singletop")
              # this is for condor submission
              job_name_syst_part_modified, index_ = get_sample_name_index(job_name_syst_part)
              bash_script.write("condor_submit job.{0}.{1}.{2}.py.{2}.sub >> tmp/job.{0}.{1}.{2}.py.{2}.log \n".format(job_name_modified,job_name_syst_part_modified, index_))
        
        elif not any(x in _file for x in match_list):
          if(set(list_of_keys) != set(self.key_list_other_sample)):
            if(debug): print("corrupted file {} \n".format(_file))
            file_arr = _file.split(".")
            job_name_sample_part = file_arr[1]
            job_name_modified = job_name_sample_part.replace("ttgamma_prod", "singletop")
            job_name_syst_part_modified, index_ = get_sample_name_index(job_name_syst_part)
            bash_script.write("condor_submit job.{0}.{1}.{2}.py.{2}.sub >> tmp/job.{0}.{1}.{2}.py.{2}.log \n".format(job_name_modified,job_name_syst_part_modified, index_))
    bash_script.close()

        
#  # find the diff files with nominal
#  def write_to_bash_script(self, name_of_script):
#      bash_script = open("{}".format(name_of_script), "w")
#      bash_script.write("#!/usr/bin/env python \n")
#      for key in self.folders_n_files:
#        file_list = list(set(self.nominal_list) - set(self.folders_n_files[key]))
#        # create job and submit
#        # split the key and get the syst name
#        key_arr = key.split("/")
#        job_name_syst_part = key_arr[len(key_arr)-1]
#        # split value and get the sample name
#        for file in file_list:
#            file_arr = file.split(".")
#            job_name_sample_part = file_arr[1]
#            bash_script.write("python job.{0}.{1}.py >> job.{0}.{1}.py.log".format(job_name_sample_part,job_name_syst_part))
#      bash_script.close()



if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--path', type = str, help='path to the folder where I want to check the difference of the file, eg. /Users/buddhadebmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v4/tty_CR' )
    parser.add_argument('--bash-filename', type=str, help='output bash script name')
    parser.add_argument('--run-dir', type=str, help='run dir')
    parser.add_argument('--submit', type=bool, help='no dry; lets submit', default=False)
    args = parser.parse_args()

    #path = '/eos/home-b/bmondal/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v4/tty_CR'
    #path = '/afs/cern.ch/user/b/bmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v1/tty_dec_CR/'
    #path = '/afs/cern.ch/user/b/bmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v1/fakes_CR/'
    #path = '/afs/cern.ch/user/b/bmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v1/other_photons_CR/'
    path = args.path
    obj =  FindImpurityInRootFile(path)
    obj.get_list_in_ref_samples("{}/nominal_9999/".format(path))
    #obj.impure_files("corrupted_file_tty_CR.sh")
    #obj.impure_files("corrupted_file_fakes_CR.sh")
    obj.impure_files(args.bash_filename)
