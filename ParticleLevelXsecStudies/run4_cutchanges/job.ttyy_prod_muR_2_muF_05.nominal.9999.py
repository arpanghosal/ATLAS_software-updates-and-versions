#!/usr/bin/env python
import sys
sys.path.append('/home/g051663/BD_updated_folder/ljet_analysis/python')
from ROOT import gSystem, TH1
TH1.AddDirectory(False)
gSystem.Load("../build/libAnalysis.so")
from Samples import *
from Algorithms import * 
eventLoop = Sample_ttyy_prod_muR_muF("ttyy_prod_muR_2_muF_05",97)
algs = []
algs += [ Fine_Binning() ]
eventLoop.addAlgorithms( algs )
eventLoop.setTreeName("nominal")
eventLoop.set_eventweight_with_objsyst("")
eventLoop.execute()
eventLoop.save("nominal_9999", "/home/g051663/BD_updated_folder/ljet_analysis/run4_cutchanges/")
if(eventLoop.get_execute_particle()):
  eventLoop.setTreeName("particleLevel")
  eventLoop.set_update_rootfile("True")
  eventLoop.set_eventweight_with_objsyst("")
  eventLoop.execute()
  eventLoop.save("nominal_9999", "/home/g051663/BD_updated_folder/ljet_analysis/run4_cutchanges/")
if(eventLoop.get_execute_particle()):
  eventLoop.set_update_rootfile("True")
  eventLoop.set_is_reco_nominal_matched_loop("True")
  eventLoop.set_eventweight_with_objsyst("")
  eventLoop.execute_nominal_particle()
  eventLoop.save("nominal_9999", "/home/g051663/BD_updated_folder/ljet_analysis/run4_cutchanges/")
print ("all OK")
