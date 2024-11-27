#define ParticleLevelTree_cxx
#include "include/ParticleLevelTree.h"

ParticleLevelTree::ParticleLevelTree(TTree* tree)
: m_tree(tree)
{
   // Set object pointer
   el_pt = 0;
   el_eta = 0;
   el_phi = 0;
   el_e = 0;
   el_pt_bare = 0;
   el_eta_bare = 0;
   el_phi_bare = 0;
   el_e_bare = 0;
   mu_pt = 0;
   mu_eta = 0;
   mu_phi = 0;
   mu_e = 0;
   mu_pt_bare = 0;
   mu_eta_bare = 0;
   mu_phi_bare = 0;
   mu_e_bare = 0;
   ph_pt = 0;
   ph_eta = 0;
   ph_phi = 0;
   ph_e = 0;
   jet_pt = 0;
   jet_eta = 0;
   jet_phi = 0;
   jet_e = 0;
   jet_nGhosts_bHadron = 0;
   jet_nGhosts_cHadron = 0;
   mc_generator_weights = 0;
   event_norm_vector = 0;
   dr_ph = 0;

   m_tree->SetBranchAddress("weight_mc", &weight_mc, &b_weight_mc);
   m_tree->SetBranchAddress("eventNumber", &eventNumber, &b_eventNumber);
   m_tree->SetBranchAddress("runNumber", &runNumber, &b_eventNumber);
   m_tree->SetBranchAddress("weight_pileup", &weight_pileup, &b_weight_pileup);
   m_tree->SetBranchAddress("el_pt", &el_pt, &b_el_pt);
   m_tree->SetBranchAddress("el_eta", &el_eta, &b_el_eta);
   m_tree->SetBranchAddress("el_phi", &el_phi, &b_el_phi);
   m_tree->SetBranchAddress("el_e", &el_e, &b_el_e);
   m_tree->SetBranchAddress("el_pt_bare", &el_pt_bare, &b_el_pt_bare);
   m_tree->SetBranchAddress("el_eta_bare", &el_eta_bare, &b_el_eta_bare);
   m_tree->SetBranchAddress("el_phi_bare", &el_phi_bare, &b_el_phi_bare);
   m_tree->SetBranchAddress("el_e_bare", &el_e_bare, &b_el_e_bare);
   m_tree->SetBranchAddress("mu_pt", &mu_pt, &b_mu_pt);
   m_tree->SetBranchAddress("mu_eta", &mu_eta, &b_mu_eta);
   m_tree->SetBranchAddress("mu_phi", &mu_phi, &b_mu_phi);
   m_tree->SetBranchAddress("mu_e", &mu_e, &b_mu_e);
   m_tree->SetBranchAddress("mu_pt_bare", &mu_pt_bare, &b_mu_pt_bare);
   m_tree->SetBranchAddress("mu_eta_bare", &mu_eta_bare, &b_mu_eta_bare);
   m_tree->SetBranchAddress("mu_phi_bare", &mu_phi_bare, &b_mu_phi_bare);
   m_tree->SetBranchAddress("mu_e_bare", &mu_e_bare, &b_mu_e_bare);
   m_tree->SetBranchAddress("ph_pt", &ph_pt, &b_ph_pt);
   m_tree->SetBranchAddress("ph_eta", &ph_eta, &b_ph_eta);
   m_tree->SetBranchAddress("ph_phi", &ph_phi, &b_ph_phi);
   m_tree->SetBranchAddress("ph_e", &ph_e, &b_ph_e);
   m_tree->SetBranchAddress("jet_pt", &jet_pt, &b_jet_pt);
   m_tree->SetBranchAddress("jet_eta", &jet_eta, &b_jet_eta);
   m_tree->SetBranchAddress("jet_phi", &jet_phi, &b_jet_phi);
   m_tree->SetBranchAddress("jet_e", &jet_e, &b_jet_e);
   m_tree->SetBranchAddress("jet_nGhosts_bHadron", &jet_nGhosts_bHadron, &b_jet_nGhosts_bHadron);
   m_tree->SetBranchAddress("jet_nGhosts_cHadron", &jet_nGhosts_cHadron, &b_jet_nGhosts_cHadron);
   m_tree->SetBranchAddress("met_met", &met_met, &b_met_met);
   m_tree->SetBranchAddress("met_phi", &met_phi, &b_met_phi);
   m_tree->SetBranchAddress("mc_generator_weights", &mc_generator_weights, &b_mc_generator_weights);
   m_tree->SetBranchAddress("PL_ejets", &PL_ejets, &b_PL_ejets);
   m_tree->SetBranchAddress("PL_mujets", &PL_mujets, &b_PL_mujets);
   m_tree->SetBranchAddress("ejets_2015", &ejets_2015, &b_ejets_2015);
   m_tree->SetBranchAddress("ejets_2016", &ejets_2016, &b_ejets_2016);
   m_tree->SetBranchAddress("ejets_2017", &ejets_2017, &b_ejets_2017);
   m_tree->SetBranchAddress("ejets_2018", &ejets_2018, &b_ejets_2018);
   m_tree->SetBranchAddress("mujets_2015", &mujets_2015, &b_mujets_2015);
   m_tree->SetBranchAddress("mujets_2016", &mujets_2016, &b_mujets_2016);
   m_tree->SetBranchAddress("mujets_2017", &mujets_2017, &b_mujets_2017);
   m_tree->SetBranchAddress("mujets_2018", &mujets_2018, &b_mujets_2018);
   m_tree->SetBranchAddress("event_lumi", &event_lumi, &b_event_lumi);
   m_tree->SetBranchAddress("event_norm", &event_norm, &b_event_norm);
   m_tree->SetBranchAddress("event_norm_vector", &event_norm_vector, &b_event_norm_vector);
   m_tree->SetBranchAddress("dr_ph", &dr_ph, &b_dr_ph);
}
