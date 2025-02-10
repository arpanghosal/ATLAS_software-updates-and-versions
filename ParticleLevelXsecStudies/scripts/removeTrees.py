#!/usr/bin/env python
'''
In Andreas's mini-ntuple contains unnecessary backup tree. this consumes double space. this scripts
deletes trees with backup namecycle ("tree;1")
'''

'''
root -l removeTree.C'("~/eos/tmp/mc16a_TOPQ1_ttgamma_NLO_prod504554.2.root", "nominal;1")'
'''

import os
import ROOT

debug = True 
dry = False 
namecycle_to_delete = ";1"# ";1" is for backup cycle

def get_tree_list(file):
  file = ROOT.TFile(file,'read')
  list_of_keys = file.GetListOfKeys()
  key_name_list = []
  for key in list_of_keys:
    key_name_list.append(key.GetName())

  if(debug): print("list of keys: {}".format(key_name_list))
  return key_name_list

def remove_tree(file, input_path):
  input_file = input_path+"/"+file
  if(debug):
    print("input_file: {}\n".format(input_file))
  # check whther two files exists
  if(os.path.exists(input_file)):
    if(debug): print("files exists \n")
    # list of trees
    tree_list = get_tree_list(input_file)
    for tree in tree_list:
      tree_name = tree + namecycle_to_delete 
      cmd = "root -l -q removeTree.C\'(\"{0}\", \"{1}\")\' ".format(input_file, tree_name)
      if(debug): print("printing cmd : {} \n".format(cmd))
      # run the command in shell
      print("removing tree: {}".format(tree_name))
      if not dry:
        print("================================= \n")
        if(debug): print("going to run: {}\n".format(cmd))
        stream = os.popen(cmd)
        output = stream.read()
        print(output)
        print("================================= \n")
  
  

def run():
  #path containing root files 
  input_path = "/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_prod/" 
  file_list = os.listdir(input_path) # these are the files 
  if(debug): print(file_list)
  for file in file_list:
    remove_tree(file, input_path)

    

if __name__=="__main__":
    run()

