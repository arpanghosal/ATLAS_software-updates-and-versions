//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Wed Jun  1 09:35:22 2022 by ROOT version 6.24/06
// from TTree particleLevel/tree
// found on file: mc16a_TOPQ1_ttgamma_NLO_prod504554.1.root
//////////////////////////////////////////////////////////

#ifndef ParticleLevelTree_h
#define ParticleLevelTree_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.
#include "vector"

using namespace std;
class ParticleLevelTree {
public :
   ParticleLevelTree(TTree *tree);
   Float_t         weight_mc;
   ULong64_t       eventNumber;
   UInt_t          runNumber;
   Float_t         weight_pileup;
   vector<float>   *el_pt;
   vector<float>   *el_eta;
   vector<float>   *el_phi;
   vector<float>   *el_e;
   vector<float>   *el_pt_bare;
   vector<float>   *el_eta_bare;
   vector<float>   *el_phi_bare;
   vector<float>   *el_e_bare;
   vector<float>   *mu_pt;
   vector<float>   *mu_eta;
   vector<float>   *mu_phi;
   vector<float>   *mu_e;
   vector<float>   *mu_pt_bare;
   vector<float>   *mu_eta_bare;
   vector<float>   *mu_phi_bare;
   vector<float>   *mu_e_bare;
   vector<float>   *ph_pt;
   vector<float>   *ph_eta;
   vector<float>   *ph_phi;
   vector<float>   *ph_e;
   vector<float>   *jet_pt;
   vector<float>   *jet_eta;
   vector<float>   *jet_phi;
   vector<float>   *jet_e;
   vector<int>     *jet_nGhosts_bHadron;
   vector<int>     *jet_nGhosts_cHadron;
   Float_t         met_met;
   Float_t         met_phi;
   vector<float>   *mc_generator_weights;
   Int_t           ejets_2015;
   Int_t           ejets_2016;
   Int_t           ejets_2017;
   Int_t           ejets_2018;
   Int_t           mujets_2015;
   Int_t           mujets_2016;
   Int_t           mujets_2017;
   Int_t           mujets_2018;
   Int_t           PL_ejets;
   Int_t           PL_mujets;
   Float_t         event_lumi;
   Float_t         event_norm;
   vector<float>   *event_norm_vector;
   Double_t        dr_ph;

   // List of branches
   TBranch        *b_weight_mc;   //!
   TBranch        *b_eventNumber;   //!
   TBranch        *b_runNumber;   //!
   TBranch        *b_weight_pileup;   //!
   TBranch        *b_el_pt;   //!
   TBranch        *b_el_eta;   //!
   TBranch        *b_el_phi;   //!
   TBranch        *b_el_e;   //!
   TBranch        *b_el_pt_bare;   //!
   TBranch        *b_el_eta_bare;   //!
   TBranch        *b_el_phi_bare;   //!
   TBranch        *b_el_e_bare;   //!
   TBranch        *b_mu_pt;   //!
   TBranch        *b_mu_eta;   //!
   TBranch        *b_mu_phi;   //!
   TBranch        *b_mu_e;   //!
   TBranch        *b_mu_pt_bare;   //!
   TBranch        *b_mu_eta_bare;   //!
   TBranch        *b_mu_phi_bare;   //!
   TBranch        *b_mu_e_bare;   //!
   TBranch        *b_ph_pt;   //!
   TBranch        *b_ph_eta;   //!
   TBranch        *b_ph_phi;   //!
   TBranch        *b_ph_e;   //!
   TBranch        *b_jet_pt;   //!
   TBranch        *b_jet_eta;   //!
   TBranch        *b_jet_phi;   //!
   TBranch        *b_jet_e;   //!
   TBranch        *b_jet_nGhosts_bHadron;   //!
   TBranch        *b_jet_nGhosts_cHadron;   //!
   TBranch        *b_met_met;   //!
   TBranch        *b_met_phi;   //!
   TBranch        *b_mc_generator_weights;   //!
   TBranch        *b_PL_ejets;
   TBranch        *b_PL_mujets;
   TBranch        *b_ejets_2015;   //!
   TBranch        *b_ejets_2016;   //!
   TBranch        *b_ejets_2017;   //!
   TBranch        *b_ejets_2018;   //!
   TBranch        *b_mujets_2015;   //!
   TBranch        *b_mujets_2016;   //!
   TBranch        *b_mujets_2017;   //!
   TBranch        *b_mujets_2018;   //!
   TBranch        *b_event_lumi;   //!
   TBranch        *b_event_norm;   //!
   TBranch        *b_event_norm_vector;   //!
   TBranch        *b_dr_ph; 

protected:
   TTree *m_tree=0;
};

#endif

