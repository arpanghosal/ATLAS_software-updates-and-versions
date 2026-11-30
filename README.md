# Software Updates and Versions

Code and script dumps.

**CERN account:** arpan.ghosal@cern.ch

## Tree overview

- **Analysis workflow folders:** `ttyy_config`, `AddVariablesToNtuples`, `Analysis_Workflow`, `BDT_work`, `Fit_Runs`, `ParticleLevelXsecStudies`, `PostAnalysisSubmissions`, `RivetRoutines`, `event_generation`
- **SW checks, test runs, studies:** `DDM`, `Blinder`, `Tutorials`, `Yields_checks_perProcess`
- **Scripts and config files:** `scripts_and_configFiles`

## Tree structure

> TODO

```text
.
|-- AddVariablesToNtuples
|   |-- calculateDeltaR.C
|   `-- fill_pcbt.C
|-- Analysis_Workflow
|   `-- ROOT_Scripts
|       |-- AddVariablesToNtuples
|       `-- file_manipulation
|-- BDT_work
|   |-- Sep2024_BDTInjectionScript
|   |   `-- rootinject_script.py
|   `-- injection_script_sans_MVATrainer_outdated
|       |-- SetupInjection.sh
|       |-- faulty_inject.py
|       |-- instructions.txt
|       `-- rootinject.py
|-- DDM
|   |-- README.md
|   |-- check_numbers.sh
|   |-- original
|   |   |-- files_PREPARATION
|   |   |-- files_SENT
|   |   |-- sort_unique.sh
|   |   `-- used_scripts
|   `-- trash
|       |-- everything.txt
|       |-- matched_lines.txt
|       `-- non_tid-matched_linex.txt
|-- Fit_Runs
|   |-- Analysis_Config_and_Workspaces
|   |   |-- BDT_ttyy_measurement_Ratio
|   |   |-- Fit_Multifit
|   |   |-- multifit.config
|   |   |-- tty.config
|   |   `-- ttyy_ratio.config
|   `-- Fitting
|       |-- OR_study
|       |-- Stat_Only
|       |-- Sys_studies
|-- GPU_ATLAS_2025
|   |-- gpu_train
|   |   |-- CUDA
|   |   |-- Introduction
|   |   |-- JupyterNotebook.tgz
|   |   |-- START_HERE.ipynb
|   |   `-- Utilities
|   `-- readme.md
|-- MiniNtupleMaker
|   |-- README.md
|   |-- skimming_ejets_PreSelection_forMVA.cfg
|   |-- skimming_ljets_PreSelection_forMVA.cfg
|   `-- skimming_mujets_PreSelection_forMVA.cfg
|-- ParticleLevelXsecStudies
|   |-- CMakeLists.txt
|   |-- README.md
|   |-- build
|   |   |-- CMakeCache.txt
|   |   |-- CMakeFiles
|   |   |-- G__Analysis.cxx
|   |   |-- Makefile
|   |   |-- cmake_install.cmake
|   |   |-- libAnalysis.rootmap
|   |   |-- libAnalysis.so
|   |   `-- libAnalysis_rdict.pcm
|   |-- clean_runfolders.sh
|   |-- include
|   |   |-- Algorithm.h
|   |   |-- Constants.h
|   |   |-- Cut.h
|   |   |-- Data.h
|   |   |-- Data.h.backup
|   |   |-- EventLoop.h
|   |   |-- EventLoopHigerLevel.h
|   |   |-- LinkDef.h
|   |   |-- Log.h
|   |   `-- ParticleLevelTree.h
|   |-- macros
|   |   `-- addRunNumberToTree.C
|   |-- python
|   |   |-- Algorithm.py
|   |   |-- Algorithms.py
|   |   |-- EventLoop.py
|   |   |-- Jobs.py
|   |   |-- Plot.py
|   |   |-- PlotMe.py
|   |   |-- README.md
|   |   |-- Samples.py
|   |   |-- __pycache__
|   |   |-- clean.sh
|   |   |-- getInfoFromRootFile.py
|   |   |-- log.py
|   |   |-- runMe.py
|   |   |-- runMe_reco_part_not_matched.py
|   |   |-- run_which_got_crashed.py
|   |   |-- run_which_got_crashed.sh
|   |   `-- setup.sh
|   |-- run
|   |   |-- config.py
|   |   |-- event_data_SL.txt
|   |   |-- job.ttgammagamma.nominal.9999.py
|   |   |-- mc_weight_ana.txt
|   |   |-- nominal_9999
|   |   `-- tmp
|   |-- run3
|   |   |-- __pycache__
|   |   |-- config.py
|   |   |-- event_data_SL.txt
|   |   |-- job.ttgamma_prod_H7.nominal.9999.py
|   |   |-- job.ttgammagamma.nominal.9999.py
|   |   |-- job.ttgammagamma_H7.nominal.9999.py
|   |   |-- job.ttyy_FSR_down.nominal.9999.py
|   |   |-- job.ttyy_FSR_up.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_0.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_1.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_10.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_11.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_12.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_13.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_14.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_15.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_16.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_17.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_18.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_19.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_2.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_20.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_21.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_22.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_23.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_24.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_25.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_26.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_27.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_28.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_29.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_3.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_30.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_4.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_5.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_6.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_7.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_8.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_9.nominal.9999.py
|   |   |-- job.ttyy_prod_muF_down.nominal.9999.py
|   |   |-- job.ttyy_prod_muF_up.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_05_muF_2.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_2_muF_05.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_down.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_muF_down.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_muF_up.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_up.nominal.9999.py
|   |   |-- job.ttyy_var3c_down.nominal.9999.py
|   |   |-- job.ttyy_var3c_up.nominal.9999.py
|   |   |-- mc_weight_ana.txt
|   |   |-- nominal_9999
|   |   `-- tmp
|   |-- run4_cutchanges
|   |   |-- __pycache__
|   |   |-- config.py
|   |   |-- event_data_SL.txt
|   |   |-- job.ttgammagamma.nominal.9999.py
|   |   |-- job.ttgammagamma_H7.nominal.9999.py
|   |   |-- job.ttyy_FSR_down.nominal.9999.py
|   |   |-- job.ttyy_FSR_up.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_0.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_1.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_10.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_11.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_12.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_13.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_14.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_15.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_16.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_17.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_18.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_19.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_2.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_20.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_21.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_22.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_23.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_24.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_25.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_26.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_27.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_28.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_29.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_3.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_30.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_4.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_5.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_6.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_7.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_8.nominal.9999.py
|   |   |-- job.ttyy_prod_PDF4LHC_9.nominal.9999.py
|   |   |-- job.ttyy_prod_muF_down.nominal.9999.py
|   |   |-- job.ttyy_prod_muF_up.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_05_muF_2.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_2_muF_05.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_down.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_muF_down.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_muF_up.nominal.9999.py
|   |   |-- job.ttyy_prod_muR_up.nominal.9999.py
|   |   |-- job.ttyy_var3c_down.nominal.9999.py
|   |   |-- job.ttyy_var3c_up.nominal.9999.py
|   |   |-- nominal_9999
|   |   `-- tmp
|   |-- run5_phSizeCheckBeforeCuts
|   |   |-- __pycache__
|   |   |-- config.py
|   |   |-- job.ttgammagamma.nominal.9999.py
|   |   |-- job.ttgammagamma_H7.nominal.9999.py
|   |   |-- nominal_9999
|   |   `-- tmp
|   |-- scripts
|   |   |-- Bin_optimization
|   |   |-- FindImpureRootFile.py
|   |   |-- Find_folders_which_doesnt_contain_nfiles.sh
|   |   |-- MergeFilesBetweenFolders.py
|   |   |-- README.md
|   |   |-- change_namespace.py
|   |   |-- create_bkg_norm_var_samples.py
|   |   |-- create_bkg_norm_var_samples.sh
|   |   |-- create_bkg_norm_var_samples_tty_dec.py
|   |   |-- make-event-yield-pi-chart
|   |   |-- mergeFiles.sh
|   |   |-- mergeTree.C
|   |   |-- mergeTree.sh
|   |   |-- mergeTrees.py
|   |   |-- merge_particle_level
|   |   |-- removeTree.C
|   |   |-- removeTrees.py
|   |   |-- renameTree.C
|   |   |-- rename_tree.py
|   |   |-- skim-skimmed-sample.py
|   |   |-- skim_skimmed_sample.C
|   |   |-- submit_missing_jobs.py
|   |   `-- tmp.sh
|   |-- setup.sh
|   |-- share
|   |   |-- config.py.backup
|   |   |-- config.py.eft
|   |   |-- config.py.run1
|   |   |-- config.py.run2
|   |   |-- config.py.run3
|   |   |-- config.py.run4
|   |   |-- lxplus
|   |   |-- submit_missing_job.helper
|   |   `-- tty2l-example.config
|   `-- src
|       |-- Algorithm.cpp
|       |-- Algorithm.cpp.backup
|       |-- Algorithm.cpp.tmp
|       |-- Algorithm_update.cpp
|       |-- Cut.cpp
|       |-- Data.cpp
|       |-- EventLoop.cxx
|       |-- EventLoopHigerLevel.cpp
|       `-- ParticleLevelTree.C
|-- PostAnalysisSubmissions
|   `-- HEPdata
|       |-- README.md
|       |-- checks
|       `-- submitted_records
|-- README.md
|-- Reading_Parsing
|   |-- LHE_parse
|   |   |-- README.md
|   |   |-- parse_lhe.py
|   |   `-- parse_lhe_qq.py
|   `-- ReadFromRivetLogs
|       |-- README.md
|       |-- extra_lines_from_log.sh
|       `-- nlo2.log
|-- RivetRoutines
|   |-- LO_JO
|   |   |-- mc.MGPy8EG_ttyy_yprod_LO.py
|   |   `-- numberslo.txt
|   |-- NLO_JO
|   |   |-- mc.aMCPy8EG_ttyy_yprod.py
|   |   `-- numbersnlo.txt
|   |-- README.md
|   `-- tty_To_ttyy_ModifiedNewRoutine
|       |-- Ac_ttg_test.cc
|       |-- LO_2To4_results
|       |-- LO_2To8_results
|       `-- NLO_2To4_results
|-- Toys
|   |-- batch_submission.sh
|   |-- combine_toys.ipynb
|   |-- combine_toys.py
|   |-- find_common_seeds.sh
|   `-- toy_signif.py
|-- Tutorials
|   |-- HistFact_Tut
|   |   |-- config
|   |   |-- data
|   |   |-- hf001_example.C
|   |   |-- personal_tmp
|   |   |-- results
|   |   `-- results.txt
|   `-- atlas_recast_tutorial
|       `-- pyhf
|-- Yields_checks_perProcess
|   |-- Config_LeptonVetoCut_weight_bTagContinuous
|   |   |-- process_Vgamma.config
|   |   |-- process_Vgammagamma.config
|   |   |-- process_Vgammagamma_withVeto.config
|   |   |-- process_Wjets.config
|   |   |-- process_Wty_Herwig.config
|   |   |-- process_Wty_nominal.config
|   |   |-- process_Zjets.config
|   |   |-- process_diboson.config
|   |   |-- process_singletop_schan.config
|   |   |-- process_singletop_tchan.config
|   |   |-- process_ttH346189.config
|   |   |-- process_ttV.config
|   |   |-- process_ttbarFS.config
|   |   |-- process_ttbarFS_withVeto.config
|   |   |-- process_ttbar_AFII.config
|   |   |-- process_ttbar_Herwig.config
|   |   |-- process_ttbar_hdamp.config
|   |   |-- process_ttbar_pThard.config
|   |   |-- process_ttgamma_LO_H7.config
|   |   |-- process_ttgamma_NLO_H7.config
|   |   |-- process_ttgamma_NLO_var3cDown.config
|   |   |-- process_ttgamma_NLO_var3cUp.config
|   |   |-- process_ttgamma_dec_LO.config
|   |   |-- process_ttgamma_dec_LO_withVeto.config
|   |   |-- process_ttgamma_prod_NLO.config
|   |   |-- process_ttgamma_prod_NLO_withVeto.config
|   |   |-- process_ttgammagamma_Py.config
|   |   |-- process_ttgammagamma_Py_withVeto.config
|   |   `-- process_ttyy_H7.config
|   |-- Configs_and_Folders
|   |   |-- AFTER_SF_Correction
|   |   |-- automated_python_RunOverSamples.sh
|   |   |-- process_configs
|   |   |-- run.sh
|   |   `-- run_samples.py
|   `-- readme.md
|-- event_generation
|   |-- CMakeLists.txt
|   |-- JO
|   |   |-- 2014Inclusive_17.dec
|   |   |-- 999999
|   |   |-- AtRndmGenSvc.out
|   |   |-- Bdecays0.dat
|   |   |-- Bs2Jpsiphi.DEC
|   |   |-- DECAY.DEC
|   |   |-- G4particle_whitelist.txt
|   |   |-- PDGTABLE.MeV
|   |   |-- PROCNLO_loop_sm-no_b_mass_0
|   |   |-- ParticleData.local.orig.xml
|   |   |-- ParticleData.local.xml
|   |   |-- PoolFileCatalog.xml
|   |   |-- Settings_after.log
|   |   |-- Settings_before.log
|   |   |-- TestHepMC.root
|   |   |-- config.pickle
|   |   |-- eventLoopHeartBeat.txt
|   |   |-- events.lhe -> tmp_LHE_events.events
|   |   |-- inclusiveP8DsDPlus.pdt
|   |   |-- jobReport.json
|   |   |-- lhapdf-config
|   |   |-- log.generate
|   |   |-- mem.full.generate
|   |   |-- mem.summary.generate.json_snapshot
|   |   |-- ntuple.pmon.gz
|   |   |-- pdt.table
|   |   |-- proc_card_mg5.dat
|   |   |-- py.py
|   |   |-- runargs.generate.py
|   |   |-- runwrapper.generate.sh
|   |   |-- susyParticlePdgid.txt
|   |   |-- tmp_LHE_events
|   |   |-- tmp_LHE_events.events
|   |   `-- tty_yFromProd.EVNT.root
|   `-- readme.md
|-- scripts_and_configFiles
|   |-- BDT_Variable_check
|   |   |-- check_bdt_allTrees.py
|   |   |-- check_bdt_in_nominal.py
|   |   |-- output.txt
|   |   `-- readme.md
|   |-- File_Search_GLOB
|   |   |-- Jan_root_check_string.C
|   |   |-- README.md
|   |   |-- empty_file.py
|   |   |-- fake_files_1.C
|   |   |-- fake_files_2.C
|   |   |-- fake_files_3.C
|   |   |-- file_search
|   |   |-- file_search.cpp
|   |   |-- mc161.root
|   |   |-- mc162.root
|   |   |-- mc163.root
|   |   `-- mc164.root
|   |-- Merging_PDFs
|   |   |-- merge_pdfs.sh
|   |   |-- symmetrisation.txt
|   |   `-- symmetrisation_nonExperimental.txt
|   |-- PrintFileNumbers
|   |   |-- analyze_folders.sh
|   |   |-- folder_report.txt
|   |   `-- readme.md
|   |-- check_weight_scripts
|   |   |-- OUT_FILES
|   |   |-- check_weight.sh
|   |   |-- read_txt.py
|   |   |-- readme.md
|   |   `-- weights.py
|   |-- older
|   |   |-- '
|   |   |-- BDT_Var_check
|   |   |-- RootScripts
|   |   |-- automated_python_RunOverSamples.sh
|   |   |-- check_weight_scripts
|   |   |-- efakesearch.sh
|   |   |-- older_scripts
|   |   |-- readme.md
|   |   |-- run.sh
|   |   |-- run_samples.py
|   |   `-- trex-config
|   |-- panda_rucio_scripts
|   |   |-- A_dsid.txt
|   |   |-- files.sh
|   |   |-- makedir.sh
|   |   |-- pandawrapper
|   |   |-- rucio_download.sh
|   |   |-- searchfiles.sh
|   |   `-- tmp.txt
|   |-- renaming_minintuples
|   |   |-- ejets_rename.sh
|   |   `-- mujets_rename.sh
|   |-- script_to_check_AODs
|   |   |-- checkDeletedDatasets.py
|   |   `-- readme.md
|   |-- scripts_ConflictingVersions
|   |   |-- automated_python_RunOverSamples.sh
|   |   |-- efakesearch.sh
|   |   |-- scripts
|   |   `-- trex-config
|   `-- trex-config
|       |-- Amartya_tty_unfold.config
|       |-- Andreas_config_v2
|       |-- amd_tty_unfold.config
|       |-- config_MCa
|       |-- dilepton-ee.cfg
|       |-- dilepton-emu.cfg
|       |-- dilepton-kfactorCalculation.cfg
|       |-- dilepton-mumu.cfg
|       |-- dilepton.cfg
|       |-- lepfake-control-region.cfg
|       |-- mini_dilep.config
|       |-- test_dl_had.cfg
|       |-- ttgamma_4_70_0_ljets.config
|       |-- ttgamma_4_70_0_ljets_4classes_syst_test2.config
|       |-- ttgamma_Wy_base_cuts_85.config
|       |-- ttgamma_Wy_base_cuts_85_Andreas.config
|       |-- ttgamma_Wy_base_cuts_85_SF.config
|       |-- ttgamma_Wy_base_cuts_85_SF_lepfake_corrected.config
|       `-- ttgamma_Wy_base_cuts_85_clone.config
`-- ttyy_config
    `-- config_file
        `-- model6_trial2_withExtrapolatedJets.config

123 directories, 355 files
```
