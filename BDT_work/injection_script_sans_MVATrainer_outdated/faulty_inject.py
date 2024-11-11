#!/usr/bin/env python3

import uproot
import pickle
import numpy as np
import awkward as ak
from tqdm import tqdm
import os
import sys
from multiprocessing import Pool, freeze_support, RLock, current_process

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
    'ph_e[:,0]', 
    'ph_e[:,1]', 
    #'ph_phi[:,0]', 
    #'ph_phi[:,1]',
    'ph_mlph_closest[:,0]', 
    'ph_mlph_closest[:,1]',
    'diph_M', 
    #'event_njets',
    #'event_HT', 
    #'event_ST', 
    'event_nbjets77', 
    'dr_lep_ph0', 
    'dr_lep_ph1',
    'ph_conversion_type[:,1]', 
    'ph_conversion_type[:,0]',
    'ph_mphb77_closest[:,0]',
    'ph_mphb77_closest[:,1]',
    #'ph_drphb77_leading_pt[:,0]', 
    #'ph_drphb77_leading_pt[:,1]',
    'm_AllObjects',
    #'m_ph_bjet', 
     #'dr_lep_bjetscore', 
    'jet_DL1r_bjetscore'
]

nfolds = 4
model_files = [
    '/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/Ntuples_v2/MINI_NTUP/10062024_NewSet_updatedHFake_modellingXsec/injected_ttbar_Samples/pickle_files/CI_test_BDT_binary_Classifier_Classification-BDT_0.pkl',
    '/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/Ntuples_v2/MINI_NTUP/10062024_NewSet_updatedHFake_modellingXsec/injected_ttbar_Samples/pickle_files/CI_test_BDT_binary_Classifier_Classification-BDT_1.pkl',
    '/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/Ntuples_v2/MINI_NTUP/10062024_NewSet_updatedHFake_modellingXsec/injected_ttbar_Samples/pickle_files/CI_test_BDT_binary_Classifier_Classification-BDT_2.pkl',
    '/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/Ntuples_v2/MINI_NTUP/10062024_NewSet_updatedHFake_modellingXsec/injected_ttbar_Samples/pickle_files/CI_test_BDT_binary_Classifier_Classification-BDT_3.pkl',
]

inp_dir = sys.argv[1]
out_dir = sys.argv[2]

fnames = os.listdir(inp_dir)
os.makedirs(out_dir, exist_ok=True)

def inject(fname):
    current = current_process()
    pos = current._identity[0]-1
    models = []
    for model_file in model_files:
        with open(model_file, 'rb') as f:
            model = pickle.load(f)
        models.append(model)
    
    f = uproot.open(os.path.join(inp_dir, fname))
    fout = uproot.recreate(os.path.join(out_dir, fname))
    
    class_dict = f.classnames()
    tree_names = [k for k in class_dict.keys() if class_dict[k]=='TTree']
    
    for tree_name in tqdm(tree_names, desc=fname, position=pos):
        try:
           tree = f[tree_name]
           eventNumbers = tree['eventNumber'].array(library='np')
           X = tree.arrays(feature_cols, library='pd')
           cond_folds = [eventNumbers%nfolds == fold for fold in range(nfolds)]
           BDT_scores_folds = [model.predict_proba(X)[:,1] for model in models]
           BDT_scores = np.select(cond_folds, BDT_scores_folds)
    
           data = tree.arrays(filter_branch=lambda br: not br.name.startswith('klfitter'))
           data['BDT_Output'] = BDT_scores
           el_pt = data['el_pt']
           data = data[ak.count(el_pt, axis=-1)==1]
           fout[tree_name.split(';')[0]] = {k:data[k] for k in ak.fields(data)}
        except Exception as e:
           print("Error reading tree: ", tree_name, " of file ", fname)
           print(e)
            
    fout.close()
    f.close()

freeze_support()
with Pool(8, initializer=tqdm.set_lock, initargs=(tqdm.get_lock(),)) as p:
    p.map(inject, fnames)
print('\n' * (len(fnames) + 1))
