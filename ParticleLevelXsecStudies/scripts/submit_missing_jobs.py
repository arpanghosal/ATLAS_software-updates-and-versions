#!/usr/bin/env python

"""
This script compares the every folder with a nominal folder, checks that all files are present comparing with nominal folder. If there is missing files in a folder, it creates python job option.

@param comparewith_folder: this is the nominal folder. generally use "nominal" folder. but sometimes your nominal folder contains modelling variations and you don't wanna use those for comparison purpose
"""

import os
import argparse
from subprocess import call
import subprocess

debug = False
#comparewith_folder ="nominal"
#comparewith_folder ="JET_Pileup_OffsetMu__1down_9999"
remove_tty_nominal = True
remove_tty_prod = False
remove_tty_ehfake = False
dry = True

def get_sample_name_index(string_): # take string AA_BB_CC_9999 and return AA_BB_CC and 9999
  print("{}".format(string_))
  splitted_string=string_.split("_")
  index_ = splitted_string[len(splitted_string)-1]
  temp_string = splitted_string[0]
  for i in range(1,(len(splitted_string)-1)):
    temp_string += "_"+splitted_string[i]
  print "{}     {}".format(temp_string,index_)
  return temp_string, index_



def find_second_largest_folder(path):
  dir_ = path
  print(dir_)
  cmd = "/usr/bin/du -sk {}* | sort -nr| awk '{}'".format(dir_, '{ print $2 }') # sort high size to low size # with awk only printing the file name not the size
  #print(cmd)
  out =  subprocess.check_output(cmd, shell=True)
  #print("type of out : {}".format(type(out)))
  folders = out.split("\n")
  second_large_folder  = folders[1]
  second_large_folder_name = second_large_folder.split("/")
  return second_large_folder_name[len(second_large_folder_name) - 1]


# dir
run_dir = "run"

class ManipulateFolder():
  def __init__(self,path):
    self.path = path
    comparewith_folder = find_second_largest_folder(self.path)
    print(">>>>>> Using folder to compare with: {} <<<<<<<<<<<<<<<<".format(comparewith_folder))
    self.nominal_list = self.get_nominal_files_list(comparewith_folder)
    # key:folername values:list of files
    self.folders_n_files = {}
    # list of other (except ttgamma_prod) jobs
    self.list_jobs_others = [] 

  def get_nominal_files_list(self,folder):
    file_list = os.listdir("{0}/{1}".format(self.path, folder))
    if(debug): print("printing file list {}".format(file_list) )
    return file_list

  def get_folder_n_files(self):
    # root prints: /Users/buddhadebmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v5/tty_CR/CategoryReduction_JET_EffectiveNP_Detector1__1up
    # /Users/buddhadebmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v5/tty_CR/CategoryReduction_JET_EffectiveNP_Detector1__1down
    #...
    for root, folder, files in os.walk(self.path):
      file_list = []
      for file in files:
        file_list.append(file)
      self.folders_n_files[root] = file_list # at the end i get total path to the folder (root) and the files inside the folder(file_lsit); storing this in a dict

  # submit job to the condor (other (not ttgamma_prod) jobs )
  def submit_job_to_condor(self):
    num_jobs = len(self.list_jobs_others) # number of broken jobs
    num_jobs_submit_one_go = 20
    for job_index in range(0, len(self.list_jobs_others), num_jobs_submit_one_go):
      # create executable
      executable_others = "submit_missing_job."+str(job_index)+".sh"
      f = open(executable_others, "w")
      f.write("#!/usr/bin/env bash \n")
      f.write("source {}/setup.sh \n".format(os.getenv('NTUPLE_ANALYSIS_BASE_DIR')))
      f.write("cd $NTUPLE_ANALYSIS_BASE_DIR \n")
      f.write("cd ./build \n ")
      f.write("source ../setup.sh \n")
      f.write("cd ../{}\n".format(run_dir))
      #for i in range(0, len(self.list_jobs_others), num_jobs_submit_one_go):
      job_chunk = self.list_jobs_others[job_index:job_index+num_jobs_submit_one_go] # job_chunk contains chunk list with 20 jobs
      for job in job_chunk: #iterate over job_chunk 
        f.write("{}".format(job))
      f.write("cd .. \n")
      f.close()

      condor_file_name_others = "submit_missing_job"+".others."+str(job_index)+".sub"
      condorfile=open(condor_file_name_others, "w")
      condorfile.write("executable = {}\n".format(executable_others))
      #condorfile.write("log = {}.log\n".format(condor_file_name))
      #condorfile.write("error = {}.txt\n".format(condor_file_name))
      condorfile.write("should_transfer_files = Yes\n")
      condorfile.write("when_to_transfer_output = ON_EXIT\n")
      #condorfile.write("+MaxRuntime =  espresso \n")
      condorfile.write("+MaxRuntime =  12000 \n")
      condorfile.write("queue\n")
      condorfile.close()

      call("chmod +x {}".format(executable_others), shell=True)
      condor_sub_cmd_others = "condor_submit" + " " + condor_file_name_others
      print (">>>  submitting job for {0}   <<<".format(condor_sub_cmd_others))
      if not dry: 
        call(condor_sub_cmd_others, shell=True)


  # find the diff files with nominal
  def write_to_bash_script(self, name_of_script):
      bash_script = open("{}".format(name_of_script), "w")
      bash_script.write("#!/usr/bin/env python \n")
      counter =0
      for key in self.folders_n_files:
        file_list = list(set(self.nominal_list) - set(self.folders_n_files[key]))
        # create job and submit
        # split the key and get the syst name
        key_arr = key.split("/")
        job_name_syst_part = key_arr[len(key_arr)-1]
        # split value and get the sample name
        for file in file_list:
            # hack; temporary use
            if(remove_tty_nominal):
              if ".ttgamma_nominal." in file: continue
            if(remove_tty_prod):
              if ".ttgamma_prod." in file: continue
            file_arr = file.split(".")
            job_name_sample_part = file_arr[1]
            if "data" in job_name_sample_part: continue
            if "lepfakeSF" in job_name_sample_part: continue
            if "lepfakeSF" in job_name_syst_part: continue
            if (job_name_syst_part == ""): continue
            # keep these  ""python job.{0}.{1}.py >> tmp/job.{0}.{1}.py.log" in a list for later use (submitting in condor)
            job_name_syst_part_modified, index_ = get_sample_name_index(job_name_syst_part)
            #bash_script.write("condor_submit job.{0}.{1}.{2}.py.{2}.sub >> tmp/job.{0}.{1}.{2}.py.{2}.log \n".format(job_name_modified,job_name_syst_part_modified, index_))

            self.list_jobs_others.append("python job.{0}.{1}.{2}.py >> tmp/job.{0}.{1}.{2}.py.log \n".format(job_name_sample_part,job_name_syst_part_modified, index_))
            bash_script.write("echo \">>>>>>>>>>>>>>>>>> running {} <<<<<<<<<<<<<<<<<<<<<<\" \n".format(counter))
            bash_script.write("python job.{0}.{1}.{2}.py >> tmp/job.{0}.{1}.{2}.py.log \n".format(job_name_sample_part,job_name_syst_part_modified, index_))
            counter = counter+1
      bash_script.close()

  # find the diff files with nominal
  def write_to_condor_submit_bash_script(self, name_of_script):
      bash_script = open("{}".format(name_of_script), "w")
      bash_script.write("#!/usr/bin/env python \n")
      for key in self.folders_n_files:
        file_list = list(set(self.nominal_list) - set(self.folders_n_files[key]))
        # create job and submit
        # split the key and get the syst name
        key_arr = key.split("/")
        job_name_syst_part = key_arr[len(key_arr)-1]
        # split value and get the sample name
        for file in file_list:
            # hack; temporary use
            if(remove_tty_nominal):
              if ".ttgamma_nominal." in file: continue

            if ".ttgamma_prod." in file:
              file_arr = file.split(".")
              job_name_sample_part = file_arr[1]
              job_name_sample_part = "singletop" # in submit script its creates with singletop name; needs a fix there
              if (job_name_syst_part == ""): continue
              bash_script.write("condor_submit job.{0}.{1}.py.sub \n".format(job_name_sample_part,job_name_syst_part)) # we are trying to catch file like this "job.singletop.JET_EffectiveNP_Modelling2__1up.py.sub"
              # lets submit to the condor also
              condor_sub_cmd_tty_prod = "condor_submit job.{0}.{1}.py.sub \n".format(job_name_sample_part,job_name_syst_part) # we are trying to catch file like this "job.singletop.JET_EffectiveNP_Modelling2__1up.py.sub"
              print (">>>  submitting job for {0}   <<<".format(condor_sub_cmd_tty_prod))
              if not dry: 
                call(condor_sub_cmd_tty_prod, shell=True)

      bash_script.close()


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--path', type = str, help='path to the folder where I want to check the difference of the file, eg. /Users/buddhadebmondal/eos/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v4/tty_CR' )
    parser.add_argument('--bash-filename', type=str, help='output bash script name')
    #parser.add_argument('--nominal-folder', type=str, help='nominal folder to compare with; generally the folder in which all the histogram files got created. so that we can find the missing fles in the other folders')
    parser.add_argument('--run-dir', type=str, help='run dir')
    parser.add_argument('--submit', type=bool, help='no dry; lets submit', default=False)
    #parser.add_argument('--condor-submit', type=bool, help='create script for submiting in condor')
    args = parser.parse_args()
    #comparewith_folder = args.nominal_folder
    run_dir = args.run_dir
    if (args.submit):
      dry = False
    object = ManipulateFolder(args.path)
    object.get_folder_n_files()
    object.write_to_bash_script(args.bash_filename)
    object.write_to_condor_submit_bash_script("condor_"+args.bash_filename)
    object.submit_job_to_condor()

