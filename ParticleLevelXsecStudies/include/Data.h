//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Wed Jun  1 09:36:09 2022 by ROOT version 6.24/06
// from TTree nominal/tree
// found on file: mc16a_TOPQ1_ttgamma_NLO_prod504554.1.root
//////////////////////////////////////////////////////////

#ifndef Data_h
#define Data_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.
#include "vector"

using namespace std;
class Data {
public :

   Data(TTree* tree);
   // Declaration of leaf types
   vector<float>   *mc_generator_weights;
   Float_t         weight_mc;
   Float_t         weight_pileup;
   Float_t         weight_leptonSF;
   Float_t         weight_photonSF;
   Float_t         weight_bTagSF_DL1r_Continuous;
   Float_t         weight_jvt;
   Float_t         weight_pileup_UP;
   Float_t         weight_pileup_DOWN;
   Float_t         weight_leptonSF_EL_SF_Trigger_UP;
   Float_t         weight_leptonSF_EL_SF_Trigger_DOWN;
   Float_t         weight_leptonSF_EL_SF_Reco_UP;
   Float_t         weight_leptonSF_EL_SF_Reco_DOWN;
   Float_t         weight_leptonSF_EL_SF_ID_UP;
   Float_t         weight_leptonSF_EL_SF_ID_DOWN;
   Float_t         weight_leptonSF_EL_SF_Isol_UP;
   Float_t         weight_leptonSF_EL_SF_Isol_DOWN;
   vector<float>   *weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP;
   vector<float>   *weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN;
   vector<float>   *weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP;
   vector<float>   *weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN;
   vector<float>   *weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP;
   vector<float>   *weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN;
   Float_t         weight_leptonSF_MU_SF_Trigger_STAT_UP;
   Float_t         weight_leptonSF_MU_SF_Trigger_STAT_DOWN;
   Float_t         weight_leptonSF_MU_SF_Trigger_SYST_UP;
   Float_t         weight_leptonSF_MU_SF_Trigger_SYST_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_STAT_UP;
   Float_t         weight_leptonSF_MU_SF_ID_STAT_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP;
   Float_t         weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP;
   Float_t         weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP;
   Float_t         weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP;
   Float_t         weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_MATCHING_UP;
   Float_t         weight_leptonSF_MU_SF_ID_MATCHING_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP;
   Float_t         weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_MC_XSEC_UP;
   Float_t         weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP;
   Float_t         weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP;
   Float_t         weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP;
   Float_t         weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_SYS_UP;
   Float_t         weight_leptonSF_MU_SF_ID_SYS_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_TRUTH_UP;
   Float_t         weight_leptonSF_MU_SF_ID_TRUTH_DOWN;
   Float_t         weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP;
   Float_t         weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_STAT_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_STAT_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_MC_XSEC_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_DRMUJ_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_PROBEQ_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN;
   Float_t         weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP;
   Float_t         weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN;
   Float_t         weight_leptonSF_MU_SF_TTVA_STAT_UP;
   Float_t         weight_leptonSF_MU_SF_TTVA_STAT_DOWN;
   Float_t         weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP;
   Float_t         weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN;
   Float_t         weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP;
   Float_t         weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN;
   Float_t         weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP;
   Float_t         weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN;
   Float_t         weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP;
   Float_t         weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN;
   Float_t         weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP;
   Float_t         weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN;
   Float_t         weight_photonSF_ID_UP;
   Float_t         weight_photonSF_ID_DOWN;
   Float_t         weight_photonSF_effIso_UP;
   Float_t         weight_photonSF_effIso_DOWN;
   Float_t         weight_photonSF_Trigger_UNCERT_UP;
   Float_t         weight_photonSF_Trigger_UNCERT_DOWN;
   Float_t         weight_jvt_UP;
   Float_t         weight_jvt_DOWN;
   vector<float>   *weight_bTagSF_DL1r_Continuous_eigenvars_B_up;
   vector<float>   *weight_bTagSF_DL1r_Continuous_eigenvars_C_up;
   vector<float>   *weight_bTagSF_DL1r_Continuous_eigenvars_Light_up;
   vector<float>   *weight_bTagSF_DL1r_Continuous_eigenvars_B_down;
   vector<float>   *weight_bTagSF_DL1r_Continuous_eigenvars_C_down;
   vector<float>   *weight_bTagSF_DL1r_Continuous_eigenvars_Light_down;
   ULong64_t       eventNumber;
   UInt_t          runNumber;
   vector<float>   *el_pt;
   vector<float>   *el_eta;
   vector<float>   *el_phi;
   vector<float>   *el_e;
   vector<float>   *mu_pt;
   vector<float>   *mu_eta;
   vector<float>   *mu_phi;
   vector<float>   *mu_e;
   vector<float>   *ph_pt;
   vector<float>   *ph_eta;
   vector<float>   *ph_phi;
   vector<float>   *ph_e;
   vector<float>   *jet_pt;
   vector<float>   *jet_eta;
   vector<float>   *jet_phi;
   vector<float>   *jet_e;
   vector<int>     *jet_truthflav;
   vector<char>    *jet_isbtagged_DL1r_70;
   vector<float>   *jet_DL1r;
   Double_t        dr_ph;
   Float_t         met_met;
   Float_t         met_phi;
   Float_t         event_mwt;
   Float_t         event_HT;
   Int_t           event_njets;
   Int_t           event_nbjets70;
   Char_t          event_in_overlap;
   vector<int>     *ph_good_index;
   vector<int>     *ph_true_category;
   vector<int>     *ph_conversion_type;
   vector<float>   *ph_drlph_leading;
   vector<float>   *ph_drlph_subleading;
   vector<float>   *ph_drlph_closest;
   vector<float>   *ph_mlph_closest;
   vector<char>    *ph_id_tight;
   vector<char>    *ph_id_tight_relaxed;
   vector<char>    *ph_iso_FCT;
   vector<float>   *ph_drphb70_leading_pt;
   vector<float>   *ph_drphb70_subleading_pt;
   vector<float>   *ph_drphb70_leading_score;
   vector<float>   *ph_drphb70_subleading_score;
   vector<float>   *ph_drphb70_closest;
   vector<float>   *ph_mphb70_closest;
   vector<float>   *el_mlb70;
   vector<float>   *el_drlb70;
   vector<float>   *mu_mlb70;
   vector<float>   *mu_drlb70;
   Float_t         event_lumi;
   Float_t         event_norm;
   vector<int>     *ph_medium_index;
   vector<double>        efakeSF;
   vector<double>        efakeSF_Up;
   vector<double>        efakeSF_Down;
   vector<double>        hfakeSF;
   vector<double>        hfakeSF_Up;
   vector<double>        hfakeSF_Down;
   Double_t        weight_leptonFake_nominal;
   Double_t        weight_leptonFake_Up;
   Double_t        weight_leptonFake_Down;
   Int_t           nTruthBJets;
   Int_t           nTruthCJets;
   vector<float>   *event_norm_vector;
   vector<int>     *jet_DL1r_index;
   vector<int>     *jet_DL1r_flag;
   Float_t         mass;
   Float_t         mass1;
   Float_t         mass2;
   Float_t         mass3;
   Float_t         mass_all;
   Float_t         mass_W_lep;
   Float_t         mass_W_had;
   Float_t         chi;
   Float_t         chi1;
   Float_t         chi2;
   Float_t         chi3;
   Float_t         lep_mlb70;
   Float_t         lep_drlb70;
   Float_t         W_pt;
   Float_t         photon_conversion_type;
   Float_t         MyModel_tty_prod;
   Float_t         MyModel_tty_dec;
   Float_t         MyModel_fakes;
   Float_t         MyModel_other_photons;

   // List of branches
   TBranch        *b_mc_generator_weights;   //!
   TBranch        *b_weight_mc;   //!
   TBranch        *b_weight_pileup;   //!
   TBranch        *b_weight_leptonSF;   //!
   TBranch        *b_weight_photonSF;   //!
   TBranch        *b_weight_bTagSF_DL1r_Continuous;   //!
   TBranch        *b_weight_jvt;   //!
   TBranch        *b_weight_pileup_UP;   //!
   TBranch        *b_weight_pileup_DOWN;   //!
   TBranch        *b_weight_leptonSF_EL_SF_Trigger_UP;   //!
   TBranch        *b_weight_leptonSF_EL_SF_Trigger_DOWN;   //!
   TBranch        *b_weight_leptonSF_EL_SF_Reco_UP;   //!
   TBranch        *b_weight_leptonSF_EL_SF_Reco_DOWN;   //!
   TBranch        *b_weight_leptonSF_EL_SF_ID_UP;   //!
   TBranch        *b_weight_leptonSF_EL_SF_ID_DOWN;   //!
   TBranch        *b_weight_leptonSF_EL_SF_Isol_UP;   //!
   TBranch        *b_weight_leptonSF_EL_SF_Isol_DOWN;   //!
   TBranch        *b_weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP;   //!
   TBranch        *b_weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN;   //!
   TBranch        *b_weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP;   //!
   TBranch        *b_weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN;   //!
   TBranch        *b_weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP;   //!
   TBranch        *b_weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Trigger_STAT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Trigger_STAT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Trigger_SYST_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Trigger_SYST_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_STAT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_STAT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_MATCHING_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_MATCHING_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_MC_XSEC_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_SYS_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_SYS_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_TRUTH_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_TRUTH_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_STAT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_STAT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_MC_XSEC_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_DRMUJ_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_PROBEQ_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_STAT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_STAT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP;   //!
   TBranch        *b_weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN;   //!
   TBranch        *b_weight_photonSF_ID_UP;   //!
   TBranch        *b_weight_photonSF_ID_DOWN;   //!
   TBranch        *b_weight_photonSF_effIso_UP;   //!
   TBranch        *b_weight_photonSF_effIso_DOWN;   //!
   TBranch        *b_weight_photonSF_Trigger_UNCERT_UP;   //!
   TBranch        *b_weight_photonSF_Trigger_UNCERT_DOWN;   //!
   TBranch        *b_weight_jvt_UP;   //!
   TBranch        *b_weight_jvt_DOWN;   //!
   TBranch        *b_weight_bTagSF_DL1r_Continuous_eigenvars_B_up;   //!
   TBranch        *b_weight_bTagSF_DL1r_Continuous_eigenvars_C_up;   //!
   TBranch        *b_weight_bTagSF_DL1r_Continuous_eigenvars_Light_up;   //!
   TBranch        *b_weight_bTagSF_DL1r_Continuous_eigenvars_B_down;   //!
   TBranch        *b_weight_bTagSF_DL1r_Continuous_eigenvars_C_down;   //!
   TBranch        *b_weight_bTagSF_DL1r_Continuous_eigenvars_Light_down;   //!
   TBranch        *b_eventNumber;   //!
   TBranch        *b_runNumber;   //!
   TBranch        *b_el_pt;   //!
   TBranch        *b_el_eta;   //!
   TBranch        *b_el_phi;   //!
   TBranch        *b_el_e;   //!
   TBranch        *b_mu_pt;   //!
   TBranch        *b_mu_eta;   //!
   TBranch        *b_mu_phi;   //!
   TBranch        *b_mu_e;   //!
   TBranch        *b_ph_pt;   //!
   TBranch        *b_ph_eta;   //!
   TBranch        *b_ph_phi;   //!
   TBranch        *b_ph_e;   //!
   TBranch        *b_jet_pt;   //!
   TBranch        *b_jet_eta;   //!
   TBranch        *b_jet_phi;   //!
   TBranch        *b_jet_e;   //!
   TBranch        *b_jet_truthflav;   //!
   TBranch        *b_jet_isbtagged_DL1r_70;   //!
   TBranch        *b_jet_DL1r;   //!
   TBranch        *b_met_met;   //!
   TBranch        *b_met_phi;   //!
   TBranch        *b_event_mwt;   //!
   TBranch        *b_event_HT;   //!
   TBranch        *b_event_njets;   //!
   TBranch        *b_event_nbjets70;   //!
   TBranch        *b_event_in_overlap;   //!
   TBranch        *b_ph_good_index;   //!
   TBranch        *b_ph_true_category;   //!
   TBranch        *b_ph_conversion_type;   //!
   TBranch        *b_ph_drlph_leading;   //!
   TBranch        *b_ph_drlph_subleading;   //!
   TBranch        *b_ph_drlph_closest;   //!
   TBranch        *b_ph_mlph_closest;   //!
   TBranch        *b_ph_id_tight;   //!
   TBranch        *b_ph_id_tight_relaxed;   //!
   TBranch        *b_ph_iso_FCT;   //!
   TBranch        *b_ph_drphb70_leading_pt;   //!
   TBranch        *b_ph_drphb70_subleading_pt;   //!
   TBranch        *b_ph_drphb70_leading_score;   //!
   TBranch        *b_ph_drphb70_subleading_score;   //!
   TBranch        *b_ph_drphb70_closest;   //!
   TBranch        *b_ph_mphb70_closest;   //!
   TBranch        *b_el_mlb70;   //!
   TBranch        *b_el_drlb70;   //!
   TBranch        *b_mu_mlb70;   //!
   TBranch        *b_mu_drlb70;   //!
   TBranch        *b_event_lumi;   //!
   TBranch        *b_event_norm;   //!
   TBranch        *b_ph_medium_index;   //!
   TBranch        *b_efakeSF;   //!
   TBranch        *b_efakeSF_Up;   //!
   TBranch        *b_efakeSF_Down;   //!
   TBranch        *b_hfakeSF;   //!
   TBranch        *b_hfakeSF_Up;   //!
   TBranch        *b_hfakeSF_Down;   //!
   TBranch        *b_weight_leptonFake_nominal;   //!
   TBranch        *b_weight_leptonFake_Up;   //!
   TBranch        *b_weight_leptonFake_Down;   //!
   TBranch        *b_nTruthBJets;   //!
   TBranch        *b_nTruthCJets;   //!
   TBranch        *b_event_norm_vector;   //!
   TBranch        *b_jet_DL1r_index;   //!
   TBranch        *b_jet_DL1r_flag;   //!
   TBranch        *b_mass;   //!
   TBranch        *b_mass1;   //!
   TBranch        *b_mass2;   //!
   TBranch        *b_mass3;   //!
   TBranch        *b_mass_all;   //!
   TBranch        *b_mass_W_lep;   //!
   TBranch        *b_mass_W_had;   //!
   TBranch        *b_chi;   //!
   TBranch        *b_chi1;   //!
   TBranch        *b_chi2;   //!
   TBranch        *b_chi3;   //!
   TBranch        *b_lep_mlb70;   //!
   TBranch        *b_lep_drlb70;   //!
   TBranch        *b_W_pt;   //!
   TBranch        *b_photon_conversion_type;   //!
   TBranch        *b_MyModel_tty_prod;   //!
   TBranch        *b_MyModel_tty_dec;   //!
   TBranch        *b_MyModel_fakes;   //!
   TBranch        *b_MyModel_other_photons;   //!
   TBranch        *b_dr_ph;

protected:
   TTree* m_tree = 0;
};

#endif
