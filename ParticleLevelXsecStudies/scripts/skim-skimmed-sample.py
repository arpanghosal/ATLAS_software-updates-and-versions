#!/usr/bin/env python

import os
from subprocess import call

dry = True 

def run():
  input_file = "/afs/cern.ch/user/b/bmondal/eos/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_prod/PL/v1/mc16a_TOPQ1_ttgamma_NLO_prod504554.1.root"
  output_file =  "/afs/cern.ch/user/b/bmondal/eos/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_prod/PL/v1/further_skimmed/mc16a_TOPQ1_ttgamma_NLO_prod504554.1.root"
  tree_name = "particleLevel"
  cut_string = "@ph_pt->size() == 1 && @jet_pt->size() >= 4 && @jet_nGhosts_bHadron->size() >= 1"
  cmd = "root -l -q skim_skimmed_sample.C\'(\"{}\", \"{}\", \"{}\", \"{}\")\' ".format(input_file, output_file, tree_name, cut_string)
  print("going to run: {} ".format(cmd))
  if not dry:
    call(cmd, shell=True)

if __name__ == "__main__":
  run()
