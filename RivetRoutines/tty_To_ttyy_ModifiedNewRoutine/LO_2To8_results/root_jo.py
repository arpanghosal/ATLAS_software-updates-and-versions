# coding=utf-8
theApp.EvtMax = -1

import os
import glob
from AthenaCommon.AppMgr import ServiceMgr as svcMgr
import AthenaPoolCnvSvc.ReadAthenaPool
from AthenaCommon.AlgSequence import AlgSequence
from Rivet_i.Rivet_iConf import Rivet_i
from GaudiSvc.GaudiSvcConf import THistSvc

svcMgr.EventSelector.InputCollections =[]
svcMgr.EventSelector.SkipBadFiles = True
svcMgr.EventSelector.BackNavigation = True
job = AlgSequence()

InputFolder = "/afs/cern.ch/user/a/aghosal/eos/ttyy_samples/Jan2025_2To4_FidKFactorChecks/EVNT_2To8/MGPy8EG_ttyy_nonallhad_LO/"

OutputRoot  = "ttyy_2To8_LO.EVNT.root"
OutputYoda  = "ttyy_2To8_LO.EVNT.yoda"

FileList = os.listdir(InputFolder)
for file in FileList:
    if not ".pool.root" in file and not "EVNT.root" in file:
        continue
    inputFile = InputFolder+file
    if os.path.exists(inputFile):
        svcMgr.EventSelector.InputCollections.append(inputFile)

rivet = Rivet_i("Rivet")
rivet.AnalysisPath = os.environ['PWD']

rivet.Analyses += [ 'Ac_ttg_test' ]
rivet.CrossSection = 0.0281
rivet.IgnoreBeamCheck = True
job += rivet
svcMgr += THistSvc()
svcMgr.THistSvc.Output = ["Rivet DATAFILE='"+OutputRoot+"' OPT='RECREATE'"]
