
# Steps to run rivet(2)
setupATLAS   
asetup AthGeneration, 21.6.16     
source setupRivet.sh     
rivet-build Rivet[routine-name].so [routine-name].cc   # rivet-buildplugin depending on release     
athena <steering-script>.py       


# Steps to run MC Job Option
## Setting up env and libs
setupATLAS  
asetup AthGeneration, 21.6.XXX, here  


The JO ("*.py") file should be inside a dummy directory (say 999999). Run the Gen_tf transform command from the parent dir of the dummy dir.

mkdir 999999  
cd 999999  
### put the JO file inside 999999  
cd ..  

## Generation command (to be run from parent directory of dummy directory)    
Gen_tf.py --ecmEnergy=13000. --firstEvent=1 --maxEvents=100 --randomSeed=123456 --jobConfig=999999 --outputEVNTFile=tty_yFromProd.EVNT.root
 
 
   -> jobConfig - the dummy directory that has the JO in it  
   -> maxEvents - no. of events to be generated (usually multiple of 10K)  
   -> *.EVNT.root - EVNT file that will be analysed with rivet in later stage
  


Once production finishes, one can check the log.generate file which would have all the run information, decay chains, events, cross-sections etc. The PROC../Subprocess folder has the Feynman diagrams. The EVNT.root file should have the meta information, which will be analysed using some rivet routine.    


# Important links
## Tutorials - some things might be outdated, relating to changing releases; please ask when in doubt  
https://twiki.cern.ch/twiki/bin/viewauth/AtlasProtected/MadGraph5aMCatNLOForAtlas   
https://twiki.cern.ch/twiki/bin/viewauth/AtlasComputing/SoftwareTutorialMonteCarlo    
https://twiki.cern.ch/twiki/bin/viewauth/AtlasComputing/SoftwareTutorialGermanyMCProd    

## pmg releases  
https://twiki.cern.ch/twiki/bin/viewauth/AtlasProtected/PmgMcSoftware#AthGeneration_project_in_rel_21    

## Helpful top pmg twiki links:
https://twiki.cern.ch/twiki/bin/viewauth/AtlasProtected/PmgTopProcesses 

https://twiki.cern.ch/twiki/bin/view/AtlasProtected/PmgSystematicUncertaintyRecipes


## job options   
ATLAS MC Job option master branch : https://gitlab.cern.ch/atlas-physics/pmg/mcjoboptions/-/tree/master   
https://gitlab.cern.ch/atlas-physics/pmg/mcjoboptions/-/blob/master/504xxx/504554/mc.aMCPy8EG_tty_yprod.py -> ttgamma with gamma from production  
https://gitlab.cern.ch/atlas-physics/pmg/mcjoboptions/-/blob/master/500xxx/500800/mc.MGPy8EG_tty_yfromdec.py -> ttgamma with gamma from decay products  
https://gitlab.cern.ch/atlas-physics/pmg/mcjoboptions/-/blob/master/508xxx/508781/mc.MGPy8EG_ttyy_nonallhad_LO.py -> ttgammagamma MG+Py (includes a gridpack)  

** Workflow and settings of job options within ATLAS keep changing with major release changes. One should take care to use a compatible release, older if necessary, for specific job options.   
Details of a sample production can be found from ami : ami.in2p3.fr/   


### Settings allowed for a JO can be found in $MADPATH (which comes alongwith Athena Generation)   
Try ..   
$ setupATLAS    
$ asetup AthGeneration, 21.6.XXX, here    
$ echo $MADPATH       
  .. will show a similar path as below, where one can go and check the settings for LO or NLO run cards.  
For e.g : In the following path, one can look at run_card.dat file to see what settings (ptl, pta, etc.) are allowed.     
/cvmfs/atlas-nightlies.cern.ch/repo/sw/21.6_AthGeneration_x86_64-centos7-gcc62-opt/sw/lcg/releases/LCG_88b/MCGenerators/madgraph5amc/2.9.9.atlas3/x86_64-centos7-gcc62-opt/Template/NLO/Cards


### To check for allowed  keywords in a specific release : (look for your specific release, the following eg. is for 21.6.57)   
/cvmfs/atlas.cern.ch/repo/sw/software/21.6/AthGeneration/21.6.57/InstallArea/x86_64-centos7-gcc62-opt/share/evgenkeywords.txt  


# Rivet  
WIP - Instructions will be added
https://gitlab.cern.ch/atlas/athena/-/tree/21.6/Generators/Rivet_i


