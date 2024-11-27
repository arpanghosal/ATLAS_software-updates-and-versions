# create bkg norm samples

### create_bkg_norm_var_samples.py/.sh for creating systematics samples by varying normalization
  to run:
   ```
   source create_bkg_norm_var_samples.sh /eos/home-b/bmondal/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v4/tty_CR/
   ```
FindImpureRootFile.py -> find the files in which tree/tdirectory missing 
submit_missing_jobs.py -> find the missing files by comparing with nominal folder and prepare a script to submit jobs
create_bk_norm_var_samples.py -> create bkg norm samples by varying each each template
mergeTrees.py -> read one tree from one file and merge to other root file (in which the tree doesn't exists. its not hadd)



# submit broken jobs this way
```
python ../scripts/submit_missing_jobs.py --path /eos/home-b/bmondal/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v1/other_photons_CR/ --bash-filename missing_jobs.sh --nominal-folder JET_JER_EffectiveNP_11__1down_PseudoData --run-dir run4 --submit

```

# Scripts for different purposes:
  - FindImpureRootFile.py: this is for finding rootfiles which has missing histograms
