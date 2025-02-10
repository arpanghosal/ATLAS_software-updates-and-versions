#!/usr/bin/env python

"""
This script will be used for deleting duplicated namespace from
unfolding inputs histogram root files
"""

import ROOT
from ROOT import gDirectory
import os

namespace = ";1"
debug = True

class RootFileManipulation:
  def __init__(self,filename, outfile):
    self.file_ = ROOT.TFile(filename,"update")
    self.outfile_ = ROOT.TFile(outfile, "recreate")

  def getall(self, d, basepath=""):
      for key in d.GetListOfKeys():
          kname = key.GetName()
          if key.IsFolder():
            self.outfile_.mkdir(kname)
            #self.outfile_.cd(kname)
            # TODO: -> "yield from" in Py3
            for i in self.getall(d.Get(kname), basepath+kname+"/"):
                yield i
          else:
              self.file_.Delete(basepath+kname+namespace)
              #self.outfile_.WriteObject(d.Get(kname),basepath+kname)
              yield basepath+kname, d.Get(kname)

  # travel through gdirectory till you find histograms
  '''
  def create_new_file_deleting_namespace(self):
    for k, o in self.getall(self.file_):
      #t = o.ClassName()+"  " if opts.FORMAT != "minimal" else ""
      #t = o.ClassName()+"  " 
      if debug: 
        print k
    self.outfile_.Close()
    '''
  def create_new_file_deleting_namespace(self):
    #outfile = ROOT.TFile(outfile, "recreate")
    keys = self.file_.GetListOfKeys()
    for key in keys:
      if debug: print("key in root file: {} \t type: {} \n".format(key.GetName(), key.IsFolder()))
      kname = key.GetName()
      # if it is directory go inside directory else 
      if key.IsFolder():
        print( "this is a folder")
      else:
        delete_obj = "\"{}{}\"".format(kname,namespace)
        gDirectory.Delete(delete_obj)
        print(" buddha {} \n".format(delete_obj))
    self.file_.Write()
    self.file_.Close()



if __name__ == "__main__":
  filepath = " ~/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v1/tty_CR/JET_JER_EffectiveNP_8__1down_PseudoData/"
  filename = "histograms.ttgamma_prod.root"
  file = filepath+"/"+filename
  tfile = ROOT.TFile(file_, "update")
  key_list = []
  for key in tfile.GetListOfKeys():
    if not key.IsFolder():
      key_list.append(key.GetName())
  print(key_list)
  for key in key_list:
    gDirectory.Delete("\"{}\"".format(key+";1"))
  tfile.Close()

  # use hadd to delete freed namespace
  cmd = "hadd -f {0}/new.{1} {0}/{1}".format(filepath, filename)
  #at the end replace with mv
  mv_cmd = "mv {0}/new.{1} {0}/{1}".format(filepath, filename)
  stream_1 = os.popen(cmd)
  stream_2 = os.popen(mv_cmd)
 