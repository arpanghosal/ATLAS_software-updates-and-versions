17.10.2025
----------

Local path of files used to create first 'meaningful' HEP data record: /Users/arpanghosal/Work/Analysis/HEPData_Oct2025/yaml_files

Link for HEPdata record: https://www.hepdata.net/record/159299
Link for profile/dashboard to access the records: https://www.hepdata.net/dashboard/

Okay, in a nutshell, create the hepdata (relevant \*.yaml files) using trex-fitter. Also the workspaces in relevant HS3 format (which harmonizes pyhf with ROOT functionalities), make a tar ball in proper environment, validate it using hepdata-validate command, then upload the tar. As simple as that!

Steps used:
------------
1. Python environment used (with hepdata-validate) -> /Users/arpanghosal/Work/Analysis/HEPData_Oct2025/hep 
$ source <>/hep/bin/activate

2. Whenever you make a file, say a \*.yaml file -> do the following:

# setting up of following env rule for macOS, so that hepdata-validation can be done directly.
$ export COPYFILE_DISABLE=1


Once you have the files needed -> cross-section.yaml, ratio.yaml, 'workspace.json' file and submission.yaml (which includes whatever needs to be included), then do the following 'for local validation':
# Making the submission tar file and then validating it
$ tar -cvf hep_ttyy.tar Cross_Section_result_ttgammagamma.yaml Ratio_result.yaml submission.yaml \*.json
$ hepdata-validate -a hep_ttyy.tar 
hep_ttyy.tar is valid.
         submission.yaml is valid HEPData submission YAML.
         Cross_Section_result_ttgammagamma.yaml is valid HEPData data YAML.
         Ratio_result.yaml is valid HEPData data YAML.

Then you can upload to HEPdata sandbox.


  
3. On creating and validating workspaces:
There are 2 methods to make the workspace file-> pyhf way (outdated, used for toys), and the new HS3 format:

In Siegen cluster, this is how it was done:
Path for checks regarding hepdata:  /data/atlastop4/ghosal/TrexFitter_Runs/IMP_FITS/Full_Run_modified_minintuples/reforming_runs/37_Analysis/Model6/Kfactor1p7/ttyy/Unblinding/FullFit/NewBDTs/BDT_PhConvLeadBinned/HEPData
For HEPdata, make sure the config file has the option added to job block: 'HEPDataFormat: TRUE'

For ttyy, both ways (pyhf and HS3 work). This is how:
# pyhf workspace (usual way as done for toys)
$ . setupATLASSi_el9.sh
$ asetup StatAnalysis,0.5.1
$ pyhf --version: 0.7.6 used
--Include data with WS 
--Run following command from outside WS folder:
$ pyhf xml2json <full_path>/ttyy_Unblinded_FullBDTRegion_NewBDT_PhConvBinned/RooStats/ttyy_Unblinded_FullBDTRegion_NewBDT_PhConvBinned.xml  > ttyy_CrossSection.json

The above will create a json file. 

# For HS3 format, trex-fitter does it simply with the 'j' step, following instructions here: https://trexfitter-docs.web.cern.ch/trexfitter-docs/latest/interfacing_tools/HS3/
$ . setupATLASSi_el9.sh
$ source /cvmfs/sft.cern.ch/lcg/views/LCG_105a/x86_64-el9-gcc13-opt/setup.sh
$ asetup StatAnalysis,0.4.3
$ #Go to the folder path, and run:
$ trex-fitter j <model>.config

Then the json files will be created. I renamed them as they are in /PostAnalysisSubmissions/HEPdata/submitted_records.
For the ratio, only the HS3 could be created; for ratio WS using pyhf, I ran into some issues of "missing mu_tty" parameter, which might be from conflicts with ROOT, so left it unless asked for.  


4. Validating the workspaces are correct, one needs to just setup a correct python env, and run the check script (in /PostAnalysisSubmissions/HEPdata/checks) which will spit out the values of all the parameters (POI and NPs) as they are in the results. These should match with the fit values.
$ . setupATLASSi_el9.sh
$ asetup StatAnalysis,0.4.3 (or whichever release, no need to setup machine since there the python version can conflict with the one here through StatAnalysis).
$ python check_pVal.py 


----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------



