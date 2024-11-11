# Note - used to run on minintuples and store WP70 bdt model output as another branch BDT_Output70
#!/usr/bin/env python3

import uproot
import pickle
import numpy as np
import awkward as ak
from tqdm import tqdm   # tqdm for multiprocessing
import os
import gc               #garbage collection and handling
import sys
import ROOT           
from array import array
from multiprocessing import Pool, freeze_support, RLock, current_process

# Feature columns will change according to BDT model you use
""" 
20 Vars
Model 1
jet_pt[:,0]
jet_pt[:,1]
met_met
ph_eta[:,0]
ph_eta[:,1]
ph_pt[:,0]
ph_pt[:,1]
ph_mlph_closest[:,0]
ph_mlph_closest[:,1]
diph_M
event_nbjets70
dr_lep_ph0
dr_lep_ph1
ph_conversion_type[:,1]
ph_conversion_type[:,0]
ph_mphb70_closest[:,0]
ph_mphb70_closest[:,1]
m_AllObjects
jet_DL1r_bjetscore
dr_ph
"""


feature_cols = [
    'jet_pt[:,0]',
    'jet_pt[:,1]', 
    # 'jet_pt[:,2]', 
    #'jet_pt[:,3]',
    #'jet_e[:,0]',
    #'jet_e[:,1]', 
    #'jet_e[:,2]', 
    #'jet_e[:,3]', 
    'met_met',
    # 'met_phi',
    'ph_eta[:,0]', 
    'ph_eta[:,1]',
    'ph_pt[:,0]', 
    'ph_pt[:,1]',
#    'ph_e[:,0]', 
#    'ph_e[:,1]', 
    #'ph_phi[:,0]', 
    #'ph_phi[:,1]',
    'ph_mlph_closest[:,0]', 
    'ph_mlph_closest[:,1]',
    'diph_M', 
    #'event_njets',
    #'event_HT', 
    #'event_ST', 
    'event_nbjets70', 
    'dr_lep_ph0', 
    'dr_lep_ph1',
    'ph_conversion_type[:,1]', 
    'ph_conversion_type[:,0]',
    'ph_mphb70_closest[:,0]',
    'ph_mphb70_closest[:,1]',
    #'ph_drphb77_leading_pt[:,0]', 
    #'ph_drphb77_leading_pt[:,1]',
    'm_AllObjects',
    #'m_ph_bjet', 
     #'dr_lep_bjetscore', 
    'jet_DL1r_bjetscore',
    'dr_ph',
]

nfolds = 4
# Pickle files path depends on where you run from - the below format is for SWAN runs, but works otherwise
model_files = [
'./CI_test_BDT_binary_Classifier_Classification-BDT_WP70_Model1_Fold0.pkl',
'./CI_test_BDT_binary_Classifier_Classification-BDT_WP70_Model1_Fold1.pkl',
'./CI_test_BDT_binary_Classifier_Classification-BDT_WP70_Model1_Fold2.pkl',
'./CI_test_BDT_binary_Classifier_Classification-BDT_WP70_Model1_Fold3.pkl',
]


inp_dir = sys.argv[1]
out_dir = sys.argv[2]

fnames = os.listdir(inp_dir)           # List of filenames 
os.makedirs(out_dir, exist_ok=True)    # Output directory to store the produced files

def inject(fname):
    """
    Opens files using uproot
    Calculates BDT output scores
    Copies all files, including all trees, to new destination
    Takes care of situations where trees might be empty using try-exceptions
    """
    current = current_process()        # returns to current process
    pos = current._identity[0] - 1     # for child process, a unique integer identifier among its siblings; index 0 would identify the first; subtract 1 as _identity[0] is 1-based

    models = [] 
    for model_file in model_files:     # Loading the pickle files
        with open(model_file, 'rb') as f:
            model = pickle.load(f)
        models.append(model)

    # Open the input file using uproot
    f = uproot.open(os.path.join(inp_dir, fname))
    class_dict = f.classnames()
    tree_names = [k for k in class_dict.keys() if class_dict[k] == 'TTree']   # Get list of TTree variables

    # Open the input file using ROOT to clone the trees
    input_file = ROOT.TFile.Open(os.path.join(inp_dir, fname))   
    output_file = ROOT.TFile(os.path.join(out_dir, fname), "RECREATE")  # Create the output file

    BDT_Output70 = array('f', [0])
    for tree_name in tqdm(tree_names, desc=fname, position=pos):   
        BDT_scores = []
        BDT_scores_folds = None
        try:
            # read the whole tree using uproot to calculate and store the BDT scores in a list
            tree = f[tree_name]
            eventNumbers = tree['eventNumber'].array(library='np')
            X = tree.arrays(feature_cols, library='pd')                             # this can be done using 'ak' as well, but version dependencies ask for pandas on lxplux machines
            cond_folds = [eventNumbers%nfolds == fold for fold in range(nfolds)]
            BDT_scores_folds = [model.predict_proba(X)[:,1] for model in models]    # calculating the BDT scores with predict_proba which uses forward pass, activation and aggregates the results
            BDT_scores = np.select(cond_folds, BDT_scores_folds).astype("float32")  # float32 conversion for the scores

        except Exception as e:
            print("Failed to process",tree_name,"of file",fname)                    # Most likely a null event file
            print(e)
            # end of uproot.

        tree = input_file.Get(tree_name)    
        output_file.cd()    

        # Clone the tree structure
        new_tree = tree.CloneTree(0)                                                # Clone tree structure, but not the entries
        new_tree.Branch("BDT_Output70", BDT_Output70, "BDT_Output70/F")               

        nEntries = tree.GetEntries()
        assert len(BDT_scores) == nEntries                                          # assert - if this breaks, the whole script breaks
        # Loop over entries and fill the new tree
        for entry in range(nEntries):
            tree.GetEntry(entry)
            BDT_Output70[0] = BDT_scores[entry]   #index important for storing the value
            new_tree.Fill()
        
        new_tree.Write()

    output_file.Close()
    input_file.Close()
    f.close()
    # Deleting loggerhead variables formed, to clear up SWAP
    del input_file 
    del output_file
    del f
    del BDT_scores_folds 
    del BDT_scores
    del models
    gc.collect()
    
    
if __name__ == "__main__":
    freeze_support()
    with Pool(48, initializer=tqdm.set_lock, initargs=(tqdm.get_lock(),)) as p:    # CPU cores being used are 8 by default, change to 4 in case you run from low memory machine
        p.map(inject, fnames)                                                                                
    print('\n' * (len(fnames) + 1))

