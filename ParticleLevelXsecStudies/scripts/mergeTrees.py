#!/usr/bin/env python
'''
In Andreas's mini-ntuple, in some of the trees there are no particleLevel trees.
On the other hand I have those samples with particleLevel tree.
This script will read particleLevel tree frome my files and write to Andreas's file.
'''

'''
find the list of files in both end
at the end we will run
root -l mergeTree.C'("~/eos/tmp/mc16a_TOPQ1_ttgamma_NLO_prod504554.2.root", "~/eos/tmp/mc16a_TOPQ1_ttgamma_NLO_prod504554.1.root", "particleLevel")'
'''

import os

debug = True
dry = False 

def add_particle_level(file, input_path_1, input_path_2):
  tree_name = "particleLevel"
  input_file_1=input_path_1+"/"+file
  input_file_2=input_path_2+"/"+file
  if(debug):
    print("input_file_1: {}\n".format(input_file_1))
    print("input_file_2: {}\n".format(input_file_2))
  # check whther two files exists
  if(os.path.exists(input_file_1) and os.path.exists(input_file_2)):
    if(debug): print("both files exists \n")
    cmd = "root -l -q mergeTree.C\'(\"{0}\", \"{1}\", \"{2}\")\' ".format(input_file_1, input_file_2, tree_name)
    if(debug): print("printing cmd : {} \n".format(cmd))
    # run the command in shell
    if not dry:
      print("================================= \n")
      print("going to run: {}\n".format(cmd))
      stream = os.popen(cmd)
      output = stream.read()
      print(output)
      print("================================= \n")

  else:
    print( "file don't exists")
  
  

def run():
  # path_1 contains root files in which particle level tree will be merged
  input_path_1 = "/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_prod/without_PL/" 
  # path_2 contains files from which particle levle tree will be read
  input_path_2 = "/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_prod/PL/"
  file_list = os.listdir(input_path_1) # these are the files 
  if(debug): print(file_list)
  for file in file_list:
    add_particle_level(file, input_path_1, input_path_2)

    

if __name__=="__main__":
    run()

