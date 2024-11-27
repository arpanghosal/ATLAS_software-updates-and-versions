#include "include/Algorithm.h"
#include <math.h>
#include "iostream"
#include "TLorentzVector.h"
#include "TTreeIndex.h"
#include "include/Log.h"
#include "include/Constants.h"

// these are for locally controlling some cuts; instead of hardcoding in the code; If I hardcode in the code I might forget to remove thosse at some point
bool tty_prod_ML_cut = false; // default true
bool tty_dec_ML_cut = false; // default true
bool fakes_ML_cut = false; // default true
bool other_photons_ML_cut = false; // default true

bool use_event_weight_1 = false; // default false 

bool debug = false;

double minDeltaR(TLorentzVector& ph_4vec, std::vector<TLorentzVector>& vec_bjet_4vec_nominal){ // first argument is a TLorentzVec, 2nd argument is vec<TLorentzvec>
  // find all the deltaR s
  std::vector<double> deltaRValues;
  for(int i=0; i < vec_bjet_4vec_nominal.size(); i++){
    deltaRValues.push_back(ph_4vec.DeltaR(vec_bjet_4vec_nominal.at(i)));
  }
  auto min_value = *std::min_element(deltaRValues.begin(), deltaRValues.end());
  return min_value;
}

int Algorithm::num_btagged_jets_PL(double pt_threshold){
  int num_btagged_jets = 0;
  for (int index = 0; index < m_particleLevelTree->jet_nGhosts_bHadron->size(); index++){
    if (!(m_particleLevelTree->jet_pt->at(index) > pt_threshold)) continue;
    //if (!(fabs(m_particleLevelTree->jet_eta->at(index)) < 2.5 )) continue;
    int nbHadrons = m_particleLevelTree->jet_nGhosts_bHadron->at(index);
    // if nbHadrons >= 1 that jet is btagged
    if(nbHadrons >= 1) ++num_btagged_jets;
  }
  return num_btagged_jets;
}
// number of jets with pt
int Algorithm::num_jets_PL(double pt_threshold){
  int num_jets = 0;
  for (int index = 0; index < m_particleLevelTree->jet_pt->size(); index++){
    if (!(m_particleLevelTree->jet_pt->at(index) > pt_threshold)) continue;
    if (!(fabs(m_particleLevelTree->jet_eta->at(index)) < 2.5 )) continue;
    ++num_jets;
  }
  return num_jets;
}


Algorithm::Algorithm() {
  log_s(3,"INFO","entering constructor Algorithm::Algorithm() ");
  // histograms are initialized using the algorithms.py
  log_s(3,"INFO","exiting constructor Algorithm::Algorithm() ");
}

void Algorithm::initialize_nominal(Data* data) {
 log_s(3,"INFO","entering Algorithm::initialize_nominal() ");
 m_data = data;
 log_s(3,"INFO","exiting Algorithm::initialize_nominal() ");
}
void Algorithm::initialize_particle(ParticleLevelTree* data) {
  log_s(3,"INFO","entering Algorithm::initialize_particle() ");
  m_particleLevelTree = data;
  log_s(3,"INFO","exiting Algorithm::initialize_particle() ");
}

void Algorithm::execute_nominal() {
  log_s(3,"INFO","entering Algorithm::execute_nominal() ");

  // apply selection. Exit if didn't pass
  if(!passedSelection_nominal()) return;
  this->m_doPassedNominal = true;

  // calculate the event weight
  calculateWeight_nominal();

  if(efake_cuts){
    m_eventWeight = m_eventWeight*m_data->efakeSF[0];//for ttgamma efake we don't care
    log_s(3,"INFO","applied efake sf weight ");
  }
  if(hfake_cuts){
    m_eventWeight = m_eventWeight*m_data->hfakeSF[0];
    log_s(3,"INFO","applied hfake sf weight ");
  }
//  if(ttyDec_event){
//    m_eventWeight = m_eventWeight*1.3*1.1584;
//    log_s(3,"INFO","applied tty dec k-factor weight ");
//    // correct event norm; don't use the one stored in tree
//  }
  if(ttyProd_event){
    log_s(3,"INFO","applied correct event norm  ");
  }


  log_s(3,"INFO","event weight before filling the histogram: %f", m_eventWeight);

  if((m_data->ph_pt->at(0) > 29000) && (m_data->ph_pt->at(0) < 31000)){
    this->hist_event_weights->Fill(m_data->eventNumber,m_eventWeight);
    if (m_data->eventNumber == 7569832) {
      std::cout<<"corrupted event weight: "<<m_eventWeight<<" \t event number "<<m_data->eventNumber<<"\t run number "<<m_data->runNumber<<std::endl;
      return;
    }
  }


  // fill the plots
  fillPlots_nominal();
  log_s(3,"INFO","exiting Algorithm::execute_nominal() ");
}

void Algorithm::execute_particle() {
  log_s(3,"INFO","entering Algorithm::execute_particle() ");

// apply selection. Exit if didn't pass
  if(!passedSelection_particle()) return;
  this->m_doPassedParticle = true;

// calculate the event weight
  calculateWeight_particle();

  // fill the plots
  if (abs(this->m_eventWeight)>100)  
  {
    std::cout<<"event weight wrong"<<std::endl;
  }

  fillPlots_particle();
  log_s(3,"INFO","exiting Algorithm::execute_particle() ");
}

bool Algorithm::passedSelection_nominal() {
  log_s(3,"INFO","entering Algorithm::passedSelection_nominal() ");
  TLorentzVector el0_4vec;
  TLorentzVector mu0_4vec;
  TLorentzVector ph_4vec;
  this->hist_cutflow_reco->Fill(0);
  // efake cuts
  if(efake_cuts){
    //if(!(m_data->ph_id_tight->at(m_data->ph_good_index->at(0)) ) ) return false;
    //if(!(m_data->ph_iso_FCT->at(m_data->ph_good_index->at(0)) )  )return false;
    if(!(m_data->ph_id_tight->at(0) ) ) return false;
    if(!(m_data->ph_iso_FCT->at(0) )  )return false;

    if(!(m_data->ph_true_category->at(0) == 20 || m_data->ph_true_category->at(0) == 21)) return false;
    log_s(3,"INFO","efake cuts applied");
  }
  this->hist_cutflow_reco->Fill(1, m_eventWeight );
  if(nominal_photon_cuts){
	  if( m_data->ph_pt->size()==2 ){
	    if(!((m_data->ph_id_tight->at(0)) && (m_data->ph_id_tight->at(1)) ) )return false;
	    if(!((m_data->ph_iso_FCT->at(0)) && (m_data->ph_iso_FCT->at(1)) ) )return false;
	    //if(m_data->ph_true_category->at(0) == 20 || m_data->ph_true_category->at(0) == 21) return false;
	    //if(m_data->ph_true_category->at(0) == 10) return false;
	    if(!((m_data->ph_true_category->at(0) < 10)  &&  (m_data->ph_true_category->at(1) < 10) )) return false; // ph_true_category cut
	    log_s(3,"INFO","nominal_photon_cuts applied");}
  }
  this->hist_cutflow_reco->Fill(2, m_eventWeight);
  // hfake cuts
  if(hfake_cuts){
    if(!(m_data->ph_id_tight->at(0) )  )return false;
    if(!(m_data->ph_iso_FCT->at(0) )  )return false;
    if(!(m_data->ph_true_category->at(0) == 10)) return false;
    log_s(3,"INFO","hfake cuts applied");
  }
  this->hist_cutflow_reco->Fill(3, m_eventWeight);

  // creating separate region with NN variables
  if(is_CR_tty_prod) {
    log_s(3,"INFO","is_CR_tty_prod cuts applied");
    if(tty_prod_ML_cut) if(!(m_data->MyModel_tty_dec<0.15 && m_data->MyModel_other_photons<0.5 && m_data->MyModel_fakes<0.2) ) return false;
  }
  this->hist_cutflow_reco->Fill(4, m_eventWeight);
  if(is_CR_tty_dec) {
    log_s(3,"INFO","is_CR_tty_dec cuts applied");
    if(tty_dec_ML_cut) if(!(m_data->MyModel_tty_dec>0.25 && m_data->MyModel_other_photons<0.4) ) return false;
  }
  this->hist_cutflow_reco->Fill(5, m_eventWeight);
  if(is_CR_fakes) {
    log_s(3,"INFO","is_CR_fakes cuts applied");
    if(fakes_ML_cut) if(!(m_data->MyModel_fakes>0.2 && m_data->MyModel_tty_dec<0.15 && m_data->MyModel_other_photons<0.5) ) return false;
  }
  this->hist_cutflow_reco->Fill(6, m_eventWeight);
  if(is_CR_gamma) {
    log_s(3,"INFO","is_CR_gamma cuts applied");
    if(other_photons_ML_cut) if(!(m_data->MyModel_other_photons>0.5 || (m_data->MyModel_tty_dec>0.15 && m_data->MyModel_tty_dec<0.25) || (m_data->MyModel_tty_dec>0.25 && m_data->MyModel_other_photons>0.4)) ) return false;
  }
  this->hist_cutflow_reco->Fill(7, m_eventWeight);

  // ph cut
  if(!(fabs(m_data->ph_eta->at(0))<2.37 && (fabs(m_data->ph_eta->at(0))<1.37 || fabs(m_data->ph_eta->at(0))>1.52) && fabs(m_data->ph_eta->at(1))<2.37 && (fabs(m_data->ph_eta->at(1))<1.37 || fabs(m_data->ph_eta->at(1))>1.52) && m_data->ph_pt->size()==2) && m_data->dr_ph>0.4) return false;
  this->hist_cutflow_reco->Fill(8, m_eventWeight);
  
  // ejets cuts
  //if(m_data->ejets_2015 || m_data->ejets_2016 || m_data->ejets_2017 || m_data->ejets_2018){
  if(m_data->el_pt->size() > 0){
    if(m_data->el_pt->size()>0 && m_data->ph_pt->size() > 0){
      el0_4vec.SetPtEtaPhiE(m_data->el_pt->at(0), m_data->el_eta->at(0), m_data->el_phi->at(0), m_data->el_e->at(0));
      ph_4vec.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));
    }
    else{return false;}

    if(!(m_data->el_pt->size() == 1)) return false;
    if(!(fabs(m_data->el_eta->at(0)) < 2.47 && ((fabs(m_data->el_eta->at(0))<1.37)||(fabs(m_data->el_eta->at(0))>1.52))) ) return false;
    this->hist_cutflow_reco->Fill(9, m_eventWeight);
    //jet cut
    if(!(m_data->event_njets >= 4)) return false;
    this->hist_cutflow_reco->Fill(10, m_eventWeight);
    if(!(m_data->event_nbjets70 >= 1)) return false;
    this->hist_cutflow_reco->Fill(11, m_eventWeight);
    // DeltaR(l,y) > 0.4
    //if(!(m_data->ph_drlph_closest->at(0) > 0.4) ) return false;
    if(!(m_data->ph_drlph_leading->at(0) > 0.4 && m_data->ph_drlph_leading->at(1) > 0.4) ) return false;
    this->hist_cutflow_reco->Fill(12, m_eventWeight);
    // ph_mlph_closest not in 86.19 - 96.19
    if(m_data->ph_mlph_closest->at(0)/1000 > 86.19 && m_data->ph_mlph_closest->at(0)/1000 < 96.19  && m_data->ph_mlph_closest->at(1)/1000 > 86.19 && m_data->ph_mlph_closest->at(1)/1000 < 96.19  ) return false; 
    this->hist_cutflow_reco->Fill(13, m_eventWeight);
    //DANGER! DANGER! DANGER! 
    //uncalibrated jet cuts; FIXME Generally this should be commented out  
    // The idea is manually turning is cut I can create the template with the uncalibrated jets present
    // in different templates
    if (Configs::do_uncalibrated_jet){
      bool uncalib_l_jet = false;
      bool uncalib_c_jet = false;
      bool uncalib_b_jet = false;
      
      if (((m_data->jet_truthflav->at(0)==0 && m_data->jet_pt->at(0)/1000>300) || (m_data->jet_truthflav->at(1)==0 && m_data->jet_pt->at(1)/1000>300) || (m_data->jet_truthflav->at(2)==0 && m_data->jet_pt->at(2)/1000>300))) uncalib_l_jet = true;
      // uncalibrated c-jets
      if (((m_data->jet_truthflav->at(0)==4 && m_data->jet_pt->at(0)/1000>250) || (m_data->jet_truthflav->at(1)==4 && m_data->jet_pt->at(1)/1000>250) || (m_data->jet_truthflav->at(2)==4 && m_data->jet_pt->at(2)/1000>250))) uncalib_c_jet = true;
      // uncalibrated b-jets
      if (((m_data->jet_truthflav->at(0)==5 && m_data->jet_pt->at(0)/1000>400) || (m_data->jet_truthflav->at(1)==5 && m_data->jet_pt->at(1)/1000>400) || (m_data->jet_truthflav->at(2)==5 && m_data->jet_pt->at(2)/1000>400))) uncalib_b_jet = true;

      if (Configs::do_uncalibrated_jet_ljet && Configs::do_uncalibrated_jet_bjet && Configs::do_uncalibrated_jet_cjet){
        if(!(uncalib_l_jet || uncalib_c_jet || uncalib_b_jet)) return false;
      }
      if (Configs::do_uncalibrated_jet_ljet){
        if(!(uncalib_l_jet)) return false;
      }
      if (Configs::do_uncalibrated_jet_bjet){
        if(!(uncalib_b_jet)) return false;
      }
      if (Configs::do_uncalibrated_jet_cjet){
        if(!(uncalib_c_jet)) return false;
      }

    }

    // calculate and store deltaR here
    //reco_deltaR_y_l1 = el0_4vec.DeltaR(ph_4vec); 
    return true;
  }   // ejets cuts done
  
  //if(m_data->mujets_2015 || m_data->mujets_2016 || m_data->mujets_2017 || m_data->mujets_2018){
  if(m_data->mu_pt->size() > 0){
    if(m_data->mu_pt->size()>0 && m_data->ph_pt->size()> 0){
      mu0_4vec.SetPtEtaPhiE(m_data->mu_pt->at(0), m_data->mu_eta->at(0), m_data->mu_phi->at(0), m_data->mu_e->at(0));
      ph_4vec.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));
    }
    else{return false;}

    if(!(fabs(m_data->mu_eta->at(0))<2.5 && m_data->mu_pt->size()==1) ) return false;

    this->hist_cutflow_reco->Fill(14, m_eventWeight);
    //jet cut
    if(!(m_data->event_njets >= 4)) return false;
    this->hist_cutflow_reco->Fill(15, m_eventWeight);
    if(!(m_data->event_nbjets70 >= 1)) return false;
    this->hist_cutflow_reco->Fill(16, m_eventWeight);
    // DeltaR(l,y) > 0.4
    //if(!(m_data->ph_drlph_closest->at(0) > 0.4) ) return false;
    if(!(m_data->ph_drlph_leading->at(0) > 0.4 && m_data->ph_drlph_leading->at(1) > 0.4) ) return false;
    this->hist_cutflow_reco->Fill(17, m_eventWeight);

    //DANGER! DANGER! DANGER! 
    //uncalibrated jet cuts; FIXME Generally this should be commented out  
    // The idea is manyally turning is cut I can create the template with the uncalibrated jets present
    // in different templates
    if (Configs::do_uncalibrated_jet){
      bool uncalib_l_jet = false;
      bool uncalib_c_jet = false;
      bool uncalib_b_jet = false;
      
      if (((m_data->jet_truthflav->at(0)==0 && m_data->jet_pt->at(0)/1000>300) || (m_data->jet_truthflav->at(1)==0 && m_data->jet_pt->at(1)/1000>300) ||(m_data->jet_truthflav->at(2)==0 && m_data->jet_pt->at(2)/1000>300))) uncalib_l_jet = true;
      // uncalibrated c-jets
      if (((m_data->jet_truthflav->at(0)==4 && m_data->jet_pt->at(0)/1000>250) || (m_data->jet_truthflav->at(1)==4 && m_data->jet_pt->at(1)/1000>250) ||(m_data->jet_truthflav->at(2)==4 && m_data->jet_pt->at(2)/1000>250))) uncalib_c_jet = true;
      // uncalibrated b-jets
      if (((m_data->jet_truthflav->at(0)==5 && m_data->jet_pt->at(0)/1000>400) || (m_data->jet_truthflav->at(1)==5 && m_data->jet_pt->at(1)/1000>400) ||(m_data->jet_truthflav->at(2)==5 && m_data->jet_pt->at(2)/1000>400))) uncalib_b_jet = true;


      if (Configs::do_uncalibrated_jet_ljet && Configs::do_uncalibrated_jet_bjet && Configs::do_uncalibrated_jet_cjet){
        if(!(uncalib_l_jet || uncalib_c_jet || uncalib_b_jet)) return false;
      }
      if (Configs::do_uncalibrated_jet_ljet){
        if(!(uncalib_l_jet)) return false;
      }
      if (Configs::do_uncalibrated_jet_bjet){
        if(!(uncalib_b_jet)) return false;
      }
      if (Configs::do_uncalibrated_jet_cjet){
        if(!(uncalib_c_jet)) return false;
      }

    }
    // calculate and store deltaR here
    //reco_deltaR_y_l1 = mu0_4vec.DeltaR(ph_4vec); 
    log_s(3,"INFO","exiting Algorithm::passedSelection_nominal() ");
    return true;
  } // mujets cuts done
  log_s(3,"INFO","exiting Algorithm::passedSelection_nominal() ");
  return false;
} // for Algorithm::passed_nominal() loop



bool Algorithm::passedSelection_particle() {
  log_s(3,"INFO","entering Algorithm::passedSelection_particle() ");
  // passed all the cuts
  TLorentzVector el0_4vec;
  TLorentzVector mu0_4vec;
  TLorentzVector ph0_4vec;
  TLorentzVector ph1_4vec;
  // Photon cut
  if( m_data->ph_pt->size()==2 ){
     if(!(m_particleLevelTree->ph_pt->size() == 2)) return false;    //changed to 2 
     if(!(m_particleLevelTree->ph_pt->at(0)>20e3 && m_particleLevelTree->ph_pt->at(1)>20e3 )) return false;
     if(!(fabs(m_particleLevelTree->ph_eta->at(0))<2.37 && fabs(m_particleLevelTree->ph_eta->at(1))<2.37 )) return false;
  }
  // jet and bjet cuts
  if(!( num_jets_PL(25e3) >= 4)) return false;
  if(!( num_btagged_jets_PL(25e3) >= 1)) return false;

  //el cut
  if (m_particleLevelTree->PL_ejets ) {
    if(!(m_particleLevelTree->el_pt->size() == 1)) return false;

    el0_4vec.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(0), m_particleLevelTree->el_eta->at(0), m_particleLevelTree->el_phi->at(0), m_particleLevelTree->el_e->at(0));
    ph0_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));
    ph1_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(1), m_particleLevelTree->ph_eta->at(1), m_particleLevelTree->ph_phi->at(1), m_particleLevelTree->ph_e->at(1));

    if(!(m_particleLevelTree->el_pt->at(0) > 25e3) ) return false;
    if(!(fabs(m_particleLevelTree->el_eta->at(0)) < 2.5)  ) return false;

    hist_cutflow_part->Fill(1, m_eventWeight);
    // DeltaR(l,y) > 0.4
    if( !( (el0_4vec.DeltaR(ph0_4vec) > 0.4) &&  (el0_4vec.DeltaR(ph1_4vec) > 0.4) ) ) {
      return false;
    }
    hist_cutflow_part->Fill(4, m_eventWeight);

    return true;
  }
  
  if ( m_particleLevelTree->PL_mujets ){

    if(!(m_particleLevelTree->mu_pt->size() == 1) ) return false;

    mu0_4vec.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(0), m_particleLevelTree->mu_eta->at(0), m_particleLevelTree->mu_phi->at(0), m_particleLevelTree->mu_e->at(0));
    ph0_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));
    ph1_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(1), m_particleLevelTree->ph_eta->at(1), m_particleLevelTree->ph_phi->at(1), m_particleLevelTree->ph_e->at(1));

    if(!(m_particleLevelTree->mu_pt->at(0)>25e3) ) return false;
    if(!(fabs(m_particleLevelTree->mu_eta->at(0))<2.5) ) return false;

    hist_cutflow_part->Fill(6, m_eventWeight);

    if( !( (mu0_4vec.DeltaR(ph0_4vec) > 0.4)  &&  (mu0_4vec.DeltaR(ph1_4vec) > 0.4) ) ){
      log_s(3,"WARNING"," (mu, y ) deltaR 0.4 overlap");
      return false;
    }
    hist_cutflow_part->Fill(9, m_eventWeight);

   if(!( m_particleLevelTree->dr_ph>0.4)) return false;

    log_s(3,"INFO","exiting Algorithm::passedSelection_particle() ");
   

    return true;
  }
  log_s(3,"INFO","exiting Algorithm::passedSelection_particle() ");

  return false;
}

void Algorithm::fillPlots_nominal() {
  log_s(3,"INFO","entering Algorithm::fillPlots_nominal() ");
  // fill for ee, mumu, emu
  if(m_data->el_pt->size() > 0){
    hist_reco_pt_el->Fill(m_data->el_pt->at(0)/1000,m_eventWeight);
    hist_reco_eta_el->Fill(m_data->el_eta->at(0));
    hist_reco_phi_el->Fill(m_data->el_phi->at(0));
  }
  if(m_data->mu_pt->size() >0){
    hist_reco_pt_mu->Fill(m_data->mu_pt->at(0)/1000,m_eventWeight);
    hist_reco_eta_mu->Fill(m_data->mu_eta->at(0));
    hist_reco_phi_mu->Fill(m_data->mu_phi->at(0));
  }
  // event_mphl
  this->hist_reco_mphl->Fill(m_data->ph_mlph_closest->at(0)/1000, m_eventWeight);
  // met
  this->hist_reco_event_met->Fill(m_data->met_met/1000, m_eventWeight);
  // mt
  this->hist_reco_event_mwt->Fill(m_data->event_mwt/1000, m_eventWeight);
  // nbjet
  this->hist_reco_nbjets->Fill(m_data->event_nbjets70, m_eventWeight);
  // njet
  this->hist_reco_njets->Fill(m_data->event_njets, m_eventWeight);
  // HT
  this->hist_reco_event_ht->Fill(m_data->event_HT/1000, m_eventWeight);
  // jet
  for(int i=0; i<m_data->event_njets; i++){
    hist_reco_pt_jet->Fill(m_data->jet_pt->at(i)/1000, m_eventWeight);
    hist_reco_eta_jet->Fill(m_data->jet_eta->at(i), m_eventWeight);
  }
  // bjets 
  TLorentzVector ph_4vec = TLorentzVector();
  std::vector<TLorentzVector> bjets_4vec;
  bjets_4vec.clear();
  ph_4vec.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));
  for (int i=0; i < m_data->event_njets; i++){
    TLorentzVector vec_tmp = TLorentzVector();
    if(m_data->jet_isbtagged_DL1r_70->at(i) == 1){
      vec_tmp.SetPtEtaPhiE(m_data->jet_pt->at(i), m_data->jet_eta->at(i), m_data->jet_phi->at(i), m_data->jet_e->at(i));
      bjets_4vec.push_back(vec_tmp);
    } 
  }
  double min_deltaR_ph_bjets = minDeltaR(ph_4vec, bjets_4vec);
  hist_reco_drphb_full_weighted->Fill(min_deltaR_ph_bjets, m_eventWeight);
  // min delta R between any of the selected lepton and jets 
  TLorentzVector lep_4vec;
  std::vector<TLorentzVector> jets_4vec;
  if(is_ejet()) lep_4vec.SetPtEtaPhiE(m_data->el_pt->at(0), m_data->el_eta->at(0), m_data->el_phi->at(0), m_data->el_e->at(0)); // if ejets
  if(is_mujet()) lep_4vec.SetPtEtaPhiE(m_data->mu_pt->at(0), m_data->mu_eta->at(0), m_data->mu_phi->at(0), m_data->mu_e->at(0)); // if mujet
  for (int i=0; i < m_data->event_njets; i++){
    TLorentzVector vec_tmp = TLorentzVector();
    vec_tmp.SetPtEtaPhiE(m_data->jet_pt->at(i), m_data->jet_eta->at(i), m_data->jet_phi->at(i), m_data->jet_e->at(i));
    jets_4vec.push_back(vec_tmp);
  }
  hist_reco_drlj_full_weighted->Fill(minDeltaR(lep_4vec,jets_4vec), m_eventWeight);

  hist_events->Fill(5, m_eventWeight);
  hist_reco_ph_pt_full_weighted->Fill(m_data->ph_pt->at(0)/1000, m_eventWeight);   // FILL for both - PH0 and 1
  hist_reco_ph_eta_full_weighted->Fill(fabs(m_data->ph_eta->at(0)), m_eventWeight); // FILL for both - PH0 and 1
  //deltaR(y,l1)
  reco_deltaR_y_l1 = lep_4vec.DeltaR(ph_4vec); 
  if(Configs::do_tty_dec_norm_var){
   if (reco_deltaR_y_l1 >= 2.8){
     if (Configs::extra_wight_dr) {
       m_eventWeight = m_eventWeight*1.4/1.2;
     }
   }
  }
  hist_reco_ph_drphl1_full_weighted->Fill(reco_deltaR_y_l1, m_eventWeight); 
    // leading jet pt
  hist_reco_j1_pt_full_weighted->Fill(m_data->jet_pt->at(0)/1000, m_eventWeight);
  for (int i=0; i<m_data->jet_pt->size(); i++){
    if (m_data->jet_truthflav->at(i)==0){ //ljet
      h_reco_pt_ljet->Fill(m_data->jet_pt->at(i)/1000, m_eventWeight);
    }
    if (m_data->jet_truthflav->at(i)==4){ //cjet
      h_reco_pt_cjet->Fill(m_data->jet_pt->at(i)/1000, m_eventWeight);
    }
    if (m_data->jet_truthflav->at(i)==5){ //bjet
      h_reco_pt_bjet->Fill(m_data->jet_pt->at(i)/1000, m_eventWeight);
    }

  }

  log_s(3,"INFO","exiting Algorithm::fillPlots_nominal() ");
}

void Algorithm::fillPlots_particle(){
  log_s(3,"INFO","entering Algorithm::fillPlots_particle() ");
  //if(pass_reco_level)hist_events_reco->Fill(9);
  //if(pass_particle_level)hist_events_particle->Fill(1);
  hist_events->Fill(2, m_eventWeight);
  hist_part_ph_pt_full_weighted->Fill(m_particleLevelTree->ph_pt->at(0)/1000, m_eventWeight);   // Fill for both
  hist_part_ph_eta_full_weighted->Fill(fabs(m_particleLevelTree->ph_eta->at(0)), m_eventWeight);
  // leading jet pt
  hist_part_j1_pt_full_weighted->Fill(m_particleLevelTree->jet_pt->at(0)/1000, m_eventWeight);
  // this is just for some test whether the jet pt are ordered
  if (m_particleLevelTree->jet_pt->at(0)/1000 < m_particleLevelTree->jet_pt->at(1)/1000) 
  {
    std::cout<<"jet pt not ordered"<<std::endl;
  }
  // bjets 
  TLorentzVector ph_4vec = TLorentzVector();
  std::vector<TLorentzVector> bjets_4vec;
  bjets_4vec.clear();
  ph_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));
  for (int i=0; i < m_particleLevelTree->jet_pt->size(); i++){
    TLorentzVector vec_tmp = TLorentzVector();
    if(m_particleLevelTree->jet_nGhosts_bHadron->at(i) >= 1){
      vec_tmp.SetPtEtaPhiE(m_particleLevelTree->jet_pt->at(i), m_particleLevelTree->jet_eta->at(i), m_particleLevelTree->jet_phi->at(i), m_particleLevelTree->jet_e->at(i));
      bjets_4vec.push_back(vec_tmp);
    } 
  }
  double min_deltaR_ph_bjets = minDeltaR(ph_4vec, bjets_4vec);
  hist_part_drphb_full_weighted->Fill(min_deltaR_ph_bjets, m_eventWeight);
  // min delta R between any of the selected lepton and jets 
  TLorentzVector lep_4vec;
  std::vector<TLorentzVector> jets_4vec;
  if(is_ejet_PL()) lep_4vec.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(0), m_particleLevelTree->el_eta->at(0), m_particleLevelTree->el_phi->at(0), m_particleLevelTree->el_e->at(0)); // if ejets
  if(is_mujet_PL()) lep_4vec.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(0), m_particleLevelTree->mu_eta->at(0), m_particleLevelTree->mu_phi->at(0), m_particleLevelTree->mu_e->at(0)); // if mujet
  for (int i=0; i < m_particleLevelTree->jet_pt->size(); i++){
    TLorentzVector vec_tmp = TLorentzVector();
    vec_tmp.SetPtEtaPhiE(m_particleLevelTree->jet_pt->at(i), m_particleLevelTree->jet_eta->at(i), m_particleLevelTree->jet_phi->at(i), m_particleLevelTree->jet_e->at(i));
    jets_4vec.push_back(vec_tmp);
  }
  // just a check if the jet and photons are 0.4 apart
  //std::cout<<"DR(photon,jet) "<<minDeltaR(ph_4vec,jets_4vec)<<std::endl;
  if (minDeltaR(ph_4vec,jets_4vec) < 0.4)   //Check for both photons 
  {
    std::cout<<"photon and jet are not 0.4 apart"<<std::endl;
  }
  hist_part_drlj_full_weighted->Fill(minDeltaR(lep_4vec,jets_4vec), m_eventWeight);
  //deltaR(y,l1)
  part_deltaR_y_l1 = lep_4vec.DeltaR(ph_4vec);
  hist_part_ph_drphl1_full_weighted->Fill(part_deltaR_y_l1, m_eventWeight); 

  log_s(3,"INFO","exiting Algorithm::fillPlots_particle() ");
}



void Algorithm::execute(TChain *chain_nominal, TChain *chain_particle) {
  log_s(3,"INFO","entering Algorithm::execute(TChain *chain_nominal, TChain *chain_particle) ");

  // build TTreeIndex for later use
  TTreeIndex *nominalTreeIndex = new TTreeIndex(chain_nominal,"runNumber", "eventNumber");
  chain_nominal->SetTreeIndex(nominalTreeIndex);
  TTreeIndex *particleTreeIndex = new TTreeIndex(chain_particle,"runNumber", "eventNumber");
  chain_particle->SetTreeIndex(particleTreeIndex);
  // check if it has been built or not
  if(chain_nominal->BuildIndex("runNumber", "eventNumber") < 0){
    std::cerr << "Could not build nominal level index!" << std::endl;
  }
  if(chain_particle->BuildIndex("runNumber", "eventNumber") < 0){
    std::cerr << "Could not build particle level index!" << std::endl;
  }

  // value ph_pt
  double tmp_ph_pt_reco = 0;
  std::map<std::pair<UInt_t, ULong64_t>, double> tmp_ph_pt_part;

  double tmp_j1_pt_reco = 0;
  std::map<std::pair<UInt_t, ULong64_t>, double> tmp_j1_pt_part;

  double tmp_ph_eta_reco = 0;
  std::map<std::pair<UInt_t, ULong64_t>, double> tmp_ph_eta_part;

  double tmp_reco_deltaR_y_l1 = 0;
  std::map<std::pair<UInt_t, ULong64_t>, double> tmp_part_deltaR_y_l1;

  double tmp_reco_min_deltaR_ph_bjets = 0;
  std::map<std::pair<UInt_t, ULong64_t>, double> tmp_part_min_deltaR_ph_bjets;

  double tmp_reco_hist_part_drlj_full_weighted;
  std::map<std::pair<UInt_t, ULong64_t>, double> tmp_part_hist_part_drlj_full_weighted;

  // here we do the actual event loop
  for(int i=0; i<chain_particle->GetEntries(); ++i) {

    // event number printout
    if(i%10000==0) {
      std::cout << "Event processed particle: " << i << std::endl;
    }

    // read the data for i-th event
    chain_particle->GetEntry(i);
    UInt_t part_runNumber = m_particleLevelTree->runNumber;
    ULong64_t part_evtNumber = m_particleLevelTree->eventNumber;
    bool found_part_level = false;


    /* calculabe everything of particle level here
     * then go to the nominal tree and if this event is found, fill the plots of migration
    */
    // START OF TEMPORARILY STORING PARTICLE LEVEL INFORMATION
    // -----------------------------------------------------------------------------------------------

    found_part_level = this->passedSelection_particle();
    if (!(found_part_level)) continue; // IF PARTICLE LEVEL PASSES THEN ONLY GO AHEAD

    //log_s(3,"INFO","matched events: particle eventNumber: %f particle runNumber: %f ", m_particleLevelTree->eventNumber, m_particleLevelTree);
    log_s(3,"INFO","execute:: start of storing temporarily the particle level variables");
    tmp_ph_pt_part[std::make_pair(part_runNumber, part_evtNumber)] = m_particleLevelTree->ph_pt->at(0)/1000;
    tmp_j1_pt_part[std::make_pair(part_runNumber, part_evtNumber)] = m_particleLevelTree->jet_pt->at(0)/1000;
    tmp_ph_eta_part[std::make_pair(part_runNumber, part_evtNumber)] = m_particleLevelTree->ph_eta->at(0);
    // calculation of detaR
    TLorentzVector el0_4vec_part;
    TLorentzVector mu0_4vec_part;
    TLorentzVector ph_4vec_part;

    // fill the 4 vecs
    ph_4vec_part.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));
    if(is_ejet_PL()){
      el0_4vec_part.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(0), m_particleLevelTree->el_eta->at(0), m_particleLevelTree->el_phi->at(0), m_particleLevelTree->el_e->at(0));
      // calculate and store deltaR here
      tmp_part_deltaR_y_l1[std::make_pair(part_runNumber, part_evtNumber)] = el0_4vec_part.DeltaR(ph_4vec_part); 
    }
    if(is_mujet_PL()){ 
      mu0_4vec_part.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(0), m_particleLevelTree->mu_eta->at(0), m_particleLevelTree->mu_phi->at(0), m_particleLevelTree->mu_e->at(0));
      // calculate and store deltaR here
      tmp_part_deltaR_y_l1[std::make_pair(part_runNumber, part_evtNumber)] = mu0_4vec_part.DeltaR(ph_4vec_part); 
    }

    // bjets 
    TLorentzVector ph_4vec = TLorentzVector();
    std::vector<TLorentzVector> bjets_4vec;
    bjets_4vec.clear();
    ph_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));
    for (int i=0; i < m_particleLevelTree->jet_pt->size(); i++){
      TLorentzVector vec_tmp = TLorentzVector();
      if(m_particleLevelTree->jet_nGhosts_bHadron->at(i)>=1 ){
        vec_tmp.SetPtEtaPhiE(m_particleLevelTree->jet_pt->at(i), m_particleLevelTree->jet_eta->at(i), m_particleLevelTree->jet_phi->at(i), m_particleLevelTree->jet_e->at(i));
        bjets_4vec.push_back(vec_tmp);
      } 
    }
    tmp_part_min_deltaR_ph_bjets[std::make_pair(part_runNumber, part_evtNumber)] = minDeltaR(ph_4vec, bjets_4vec);
    // min delta R between any of the selected lepton and jets 
    TLorentzVector lep_4vec;
    if(is_ejet_PL()) lep_4vec.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(0), m_particleLevelTree->el_eta->at(0), m_particleLevelTree->el_phi->at(0), m_particleLevelTree->el_e->at(0)); // if ejets
    if(is_mujet_PL()) lep_4vec.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(0), m_particleLevelTree->mu_eta->at(0), m_particleLevelTree->mu_phi->at(0), m_particleLevelTree->mu_e->at(0)); // if mujet
    std::vector<TLorentzVector> jets_4vec;
    for (int i=0; i < m_particleLevelTree->jet_pt->size(); i++){
      TLorentzVector vec_tmp = TLorentzVector();
      vec_tmp.SetPtEtaPhiE(m_particleLevelTree->jet_pt->at(i), m_particleLevelTree->jet_eta->at(i), m_particleLevelTree->jet_phi->at(i), m_particleLevelTree->jet_e->at(i));
      jets_4vec.push_back(vec_tmp);
    }
    tmp_part_hist_part_drlj_full_weighted[std::make_pair(part_runNumber, part_evtNumber)] = minDeltaR(lep_4vec,jets_4vec);
    
    log_s(3,"INFO","execute:: end of storing temporarily the particle level variables");
    //-----------------------------------------------------------------------------------
    // END OF TEMPORARILY STORING PARTICLE LEVEL INFORMATION
  }
  //int nBytesRead = chain_nominal->GetEntryWithIndex(part_runNumber, part_evtNumber);
  // if event found in reco; then go ahead with the migration matrix
  //if(nBytesRead >= 0) {
  for (int i = 0 ; i < chain_nominal->GetEntries(); i++){
    if(i%10000==0) {
      std::cout << "Event processed nominal: " << i << std::endl;
    }

    bool found_reco_level = false;
    bool passed_reco_level = false;
    // read the data for i-th event
    chain_nominal->GetEntry(i);
    UInt_t reco_runNumber = m_data->runNumber;
    ULong64_t reco_evtNumber = m_data->eventNumber; 
    // check this event is there or not in the particle level
    if (tmp_ph_pt_part.find(std::make_pair(reco_runNumber, reco_evtNumber)) != tmp_ph_pt_part.end()) {
      found_reco_level = true;
    }
    else {
        //continue;
      found_reco_level = false;
    }
    // check whehter it passes event selection
    passed_reco_level = this->passedSelection_nominal();
    if ((!found_reco_level) && (passed_reco_level)){ // if not found particle level but passed reco level; here found_reco_level is actually whether the reco event passed particle levle selection or ot
      this->calculateWeight_nominal();
      h1_fout_ph_pt_reco_part_full_weighted->Fill(m_data->ph_pt->at(0)/1000, m_eventWeight);
      h1_fout_ph_eta_reco_part_full_weighted->Fill(fabs(m_data->ph_eta->at(0)), m_eventWeight);
      h1_fout_j1_pt_reco_part_full_weighted->Fill(m_data->jet_pt->at(0)/1000, m_eventWeight);
    }
    if (!(found_reco_level)) continue; // CHECK RECO LEVEL PASSES THE EVENT SELECTION CRITERIA
    if (!(passed_reco_level)) continue;
    // calculate event weight
    this->calculateWeight_nominal();

    //if(found_part_level && found_reco_level){ // BOTH RECO AND PARTICLE FOUND; FILL THE MIGRATION MATRICES 
      log_s(3,"INFO","execute:: found_reco_particle start of saving the variables");
      tmp_ph_pt_reco = m_data->ph_pt->at(0)/1000;
      tmp_j1_pt_reco = m_data->jet_pt->at(0)/1000;
      tmp_ph_eta_reco = m_data->ph_eta->at(0);
      h2_ph_pt_reco_part_full_weighted->Fill(tmp_ph_pt_reco,tmp_ph_pt_part[std::make_pair(reco_runNumber, reco_evtNumber)], m_eventWeight);
      h2_ph_eta_reco_part_full_weighted->Fill(fabs(tmp_ph_eta_reco),fabs(tmp_ph_eta_part[std::make_pair(reco_runNumber, reco_evtNumber)]), m_eventWeight);

      // calculation of detaR
      TLorentzVector el0_4vec_reco;
      TLorentzVector mu0_4vec_reco;
      TLorentzVector ph_4vec_reco;

      ph_4vec_reco.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));
      if(m_data->el_pt->size()> 0 && m_data->ph_pt->size() > 0){
        el0_4vec_reco.SetPtEtaPhiE(m_data->el_pt->at(0), m_data->el_eta->at(0), m_data->el_phi->at(0), m_data->el_e->at(0));
        // calculate and store deltaR here
        tmp_reco_deltaR_y_l1 = el0_4vec_reco.DeltaR(ph_4vec_reco); 
      }
      if(m_data->mu_pt->size()> 0 && m_data->ph_pt->size() > 0){
        mu0_4vec_reco.SetPtEtaPhiE(m_data->mu_pt->at(0), m_data->mu_eta->at(0), m_data->mu_phi->at(0), m_data->mu_e->at(0));
        // calculate and store deltaR here
        tmp_reco_deltaR_y_l1 = mu0_4vec_reco.DeltaR(ph_4vec_reco); 
      }
      
      // dletaR(y,l1)
      if(Configs::do_tty_dec_norm_var){
       if (tmp_reco_deltaR_y_l1 >= 2.8){
         if (Configs::extra_wight_dr) {
          m_eventWeight = m_eventWeight*1.4/1.2;
         }
       }
      }
      h2_ph_drphl1_reco_part_full_weighted->Fill(tmp_reco_deltaR_y_l1,tmp_part_deltaR_y_l1[std::make_pair(reco_runNumber, reco_evtNumber)], m_eventWeight);  
      // pt of leading jet
      h2_j1_pt_reco_part_full_weighted->Fill(tmp_j1_pt_reco, tmp_j1_pt_part[std::make_pair(reco_runNumber, reco_evtNumber)], m_eventWeight);

      // bjets 
      TLorentzVector ph_4vec = TLorentzVector();
      std::vector<TLorentzVector> bjets_4vec;
      bjets_4vec.clear();
      ph_4vec.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));
      for (int i=0; i < m_data->event_njets; i++){
        TLorentzVector vec_tmp = TLorentzVector();
        if(m_data->jet_isbtagged_DL1r_70->at(i) == 1){
          vec_tmp.SetPtEtaPhiE(m_data->jet_pt->at(i), m_data->jet_eta->at(i), m_data->jet_phi->at(i), m_data->jet_e->at(i));
          bjets_4vec.push_back(vec_tmp);
        } 
      }
      tmp_reco_min_deltaR_ph_bjets = minDeltaR(ph_4vec, bjets_4vec);
      h2_drphb_reco_part_full_weighted->Fill(tmp_reco_min_deltaR_ph_bjets, tmp_part_min_deltaR_ph_bjets[std::make_pair(reco_runNumber, reco_evtNumber)], m_eventWeight);
      // min delta R between any of the selected lepton and jets 
      TLorentzVector lep_4vec;
      if(is_ejet()) lep_4vec.SetPtEtaPhiE(m_data->el_pt->at(0), m_data->el_eta->at(0), m_data->el_phi->at(0), m_data->el_e->at(0)); // if ejets
      if(is_mujet()) lep_4vec.SetPtEtaPhiE(m_data->mu_pt->at(0), m_data->mu_eta->at(0), m_data->mu_phi->at(0), m_data->mu_e->at(0)); // if mujet
      std::vector<TLorentzVector> jets_4vec;
      for (int i=0; i < m_data->event_njets; i++){
        TLorentzVector vec_tmp = TLorentzVector();
        vec_tmp.SetPtEtaPhiE(m_data->jet_pt->at(i), m_data->jet_eta->at(i), m_data->jet_phi->at(i), m_data->jet_e->at(i));
        jets_4vec.push_back(vec_tmp);
      }
      tmp_reco_hist_part_drlj_full_weighted = minDeltaR(lep_4vec,jets_4vec);
      h2_drlj_reco_part_full_weighted->Fill(tmp_reco_hist_part_drlj_full_weighted, tmp_part_hist_part_drlj_full_weighted[std::make_pair(reco_runNumber, reco_evtNumber)], m_eventWeight); 

      log_s(3,"INFO","execute:: found_reco_particle end of saving the variables");
    //}

  }

  log_s(3,"INFO","exiting Algorithm::execute(TChain *chain_nominal, TChain *chain_particle) ");
}

void Algorithm::turnon_efakecuts() {
  log_s(3,"INFO","turning on Algorithm::efake_cuts ");
  efake_cuts = true;
}

void Algorithm::turnon_hfakecuts() {
  log_s(3,"INFO","turning on Algorithm::hfake_cuts ");
  hfake_cuts = true;

}
void Algorithm::turnon_nominalPhotonCuts() {
  log_s(3,"INFO","turning on Algorithm::nominal_photon_cuts");
  nominal_photon_cuts = true;
}
void Algorithm::turnon_ttyDec() {
  log_s(3,"INFO","turning on Algorithm::ttyDec_event ");
  ttyDec_event = true;
}
void Algorithm::turnon_ttyProd() {
  log_s(3,"INFO","turning on Algorithm::ttyProd_event ");
  ttyProd_event = true;
}

bool Algorithm::is_ejet(){
  if(m_data->el_pt->size() > 0) return true;
  else return false;
}
bool Algorithm::is_mujet(){
  if(m_data->mu_pt->size() > 0) return true;
  else return false;
}
bool Algorithm::is_ejet_PL(){
  if(m_particleLevelTree->el_pt->size() > 0) return true;
  else return false;
}
bool Algorithm::is_mujet_PL(){
  if(m_particleLevelTree->mu_pt->size() > 0) return true;
  else return false;
}

void Algorithm::calculateWeight_particle() {
  log_s(3,"INFO","entering Algorithm::calculateWeight_particle()");
  // apply the sample weight
  m_eventWeight = p_sampleWeight;

  // apply the MC weight, if requested
  m_eventWeight = 1;
  if(use_event_weight_1){
    m_eventWeight = 1;
    return;
  }

  if(this->use_muR_muF_pdf){
    //std::cout<<"using muR_muF_pdf weight with index "<<this->mc_weight_index<<std::endl;
    m_eventWeight = m_particleLevelTree->mc_generator_weights->at(this->mc_weight_index)*m_particleLevelTree->event_norm_vector->at(this->event_norm_index)*m_particleLevelTree->event_lumi; // efake and hadron fake SF not included
  }
  else{
    //m_eventWeight = m_particleLevelTree->weight_mc*m_particleLevelTree->event_norm*m_particleLevelTree->event_lumi; // efake and hadron fake SF not included
    //m_eventWeight = m_particleLevelTree->weight_mc*4.6242*1.30/5.02; // efake and hadron fake SF not included
    //m_eventWeight = m_particleLevelTree->weight_mc; // efake and hadron fake SF not included
    m_eventWeight = m_particleLevelTree->weight_mc*m_particleLevelTree->event_norm*m_particleLevelTree->event_lumi; // efake and hadron fake SF not included
    //std::cout<<"event_weight"<<"\t"<<m_eventWeight <<"\t"<<m_particleLevelTree->weight_mc<<"\t"<<m_particleLevelTree->weight_pileup<<"\t"<<m_particleLevelTree->event_norm<<"\t"<<m_particleLevelTree->event_lumi<<std::endl;

  }
  //if(Configs::do_uncalibrated_jet){
  //  m_eventWeight = m_eventWeight*0.5; 
  //}
  if(Configs::apply_additional_weight){
    m_eventWeight = m_eventWeight*Configs::additional_weight; 
  }
  if(ttyDec_event){
    m_eventWeight = m_eventWeight*1.3*1.1584;
    log_s(3,"INFO","applied tty dec k-factor weight ");
    // correct event norm; don't use the one stored in tree
  }

  log_s(3,"INFO","exiting Algorithm::calculateWeight_particle()");
}

void Algorithm::calculateWeight_nominal(){
  log_s(3,"INFO","entering Algorithm::calculateWeight_nominal()");
  // apply the sample weight 
  m_eventWeight = p_sampleWeight; 
  // apply the MC weight, if requested 
  m_eventWeight = 1; 
  if(use_event_weight_1){
    m_eventWeight = 1;
    return;
  }
  if(!p_isMC) return;


  if(this->use_muR_muF_pdf ){
    //std::cout<<"using muR_muF_pdf weight with index "<<this->mc_weight_index<<std::endl;
   m_eventWeight = m_data->mc_generator_weights->at(this->mc_weight_index)*m_data->weight_pileup*m_data->weight_leptonSF*m_data->weight_photonSF*m_data->weight_jvt*m_data->event_norm_vector->at(this->event_norm_index)*m_data->event_lumi*m_data->weight_bTagSF_DL1r_Continuous; 
   //if (m_data->ph_pt->at(0) >= 29000 && m_data->ph_pt->at(0)<30000){
    //std::cout<<"event_number: "<<m_data->eventNumber<<"\t muF event_weight: "<<m_eventWeight<<std::endl;
   //}
  } 
  else{
    //std::cout<<"event lumi reco"<<m_data->event_lumi<<std::endl;
    m_eventWeight = m_data->weight_mc*m_data->weight_pileup*m_data->weight_leptonSF*m_data->weight_photonSF*m_data->weight_jvt*m_data->event_norm*m_data->event_lumi*m_data->weight_bTagSF_DL1r_Continuous; 
    //m_eventWeight = m_data->weight_mc*m_data->weight_pileup*m_data->weight_leptonSF*m_data->weight_photonSF*m_data->weight_jvt*m_data->event_norm*m_data->event_lumi*m_data->weight_bTagSF_DL1r_Continuous*1.43; //for singletop tchan
    
    //FIXME this is a hack to create uncalibrated jet template
    // multiplying by 0.5, creating a half of the template, so that,
    // nominal = nominal_all + uncalib
    // what i want is
    // nominal^{up} = nominal_all + uncalib + uncalib*50/100
    // for now on i am just creating uncalib*0.5 templates; so that i can easily add to the nominal
    if(Configs::do_uncalibrated_jet){
      m_eventWeight = m_eventWeight*0.5; 
    }
    if(Configs::apply_additional_weight){
      m_eventWeight = m_eventWeight*Configs::additional_weight;
    }
    if(Configs::do_tty_dec_norm_var){
      m_eventWeight = m_eventWeight*1.2; 
    }
    
    
  }
  if(ttyDec_event){
    m_eventWeight = m_eventWeight*1.3*1.1584;
    log_s(3,"INFO","applied tty dec k-factor weight ");
    // correct event norm; don't use the one stored in tree
  }
  if(additionalFlagForWeight == ""){ 
  } 
  if(additionalFlagForWeight == "") return; // don't execute the below ones if not needed 
  log_s(3,"INFO","Algorithm::additionalFlagForWeight", this->additionalFlagForWeight );
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_pileup_UP"))
  { 
  if((m_data->weight_pileup_UP != 0) && (m_data->weight_pileup != 0)  && std::isfinite(m_data->weight_pileup_UP) && std::isfinite(m_data->weight_pileup))   m_eventWeight = m_eventWeight*m_data->weight_pileup_UP/m_data->weight_pileup; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_pileup_DOWN"))
  { 
  if((m_data->weight_pileup_DOWN != 0) && (m_data->weight_pileup != 0)  && std::isfinite(m_data->weight_pileup_DOWN) && std::isfinite(m_data->weight_pileup))   m_eventWeight = m_eventWeight*m_data->weight_pileup_DOWN/m_data->weight_pileup; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Trigger_UP"))
  { 
  if((m_data->weight_leptonSF_EL_SF_Trigger_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_EL_SF_Trigger_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Trigger_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Trigger_DOWN"))
  { 
  if((m_data->weight_leptonSF_EL_SF_Trigger_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_EL_SF_Trigger_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Trigger_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Reco_UP"))
  { 
  if((m_data->weight_leptonSF_EL_SF_Reco_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_EL_SF_Reco_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Reco_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Reco_DOWN"))
  { 
  if((m_data->weight_leptonSF_EL_SF_Reco_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_EL_SF_Reco_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Reco_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_ID_UP"))
  { 
  if((m_data->weight_leptonSF_EL_SF_ID_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_EL_SF_ID_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_ID_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_ID_DOWN"))
  { 
  if((m_data->weight_leptonSF_EL_SF_ID_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_EL_SF_ID_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_ID_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Isol_UP"))
  { 
  if((m_data->weight_leptonSF_EL_SF_Isol_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_EL_SF_Isol_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Isol_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Isol_DOWN"))
  { 
  if((m_data->weight_leptonSF_EL_SF_Isol_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_EL_SF_Isol_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Isol_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP"))
  {
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP->at(additionalFlagForWeight_index) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP->at(additionalFlagForWeight_index)/m_data->weight_leptonSF; 
  else if((m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP->at(0) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP->at(0)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP->at(0)/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN->at(additionalFlagForWeight_index) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN->at(additionalFlagForWeight_index)/m_data->weight_leptonSF; 
  else if((m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN->at(0) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN->at(0)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN->at(0)/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP->at(additionalFlagForWeight_index) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP->at(additionalFlagForWeight_index)/m_data->weight_leptonSF; 
  else if((m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP->at(0) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP->at(0)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP->at(0)/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN->at(additionalFlagForWeight_index) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN->at(additionalFlagForWeight_index)/m_data->weight_leptonSF; 
  else if((m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN->at(0) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN->at(0)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN->at(0)/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP->at(additionalFlagForWeight_index) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP->at(additionalFlagForWeight_index)/m_data->weight_leptonSF; 
  else if((m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP->at(0) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP->at(0)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP->at(0)/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN->at(additionalFlagForWeight_index) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN->at(additionalFlagForWeight_index)/m_data->weight_leptonSF; 
  else if((m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN->at(0) != 0) && (m_data->weight_leptonSF != 0) && std::isfinite(m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN->at(0)) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN->at(0)/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Trigger_STAT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Trigger_STAT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Trigger_STAT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Trigger_STAT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Trigger_STAT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Trigger_STAT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Trigger_STAT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Trigger_STAT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Trigger_SYST_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Trigger_SYST_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Trigger_SYST_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Trigger_SYST_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Trigger_SYST_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Trigger_SYST_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Trigger_SYST_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Trigger_SYST_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_STAT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_STAT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_STAT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_STAT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_STAT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_STAT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_STAT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_STAT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MATCHING_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_MATCHING_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_MATCHING_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MATCHING_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MATCHING_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_MATCHING_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_MATCHING_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MATCHING_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MC_XSEC_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_MC_XSEC_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_MC_XSEC_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MC_XSEC_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_SYS_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_SYS_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_SYS_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_SYS_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_SYS_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_SYS_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_SYS_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_SYS_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_TRUTH_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_TRUTH_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_TRUTH_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_TRUTH_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_TRUTH_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_TRUTH_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_TRUTH_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_TRUTH_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_STAT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_STAT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_STAT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_STAT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_STAT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_STAT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_STAT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_STAT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_MC_XSEC_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_MC_XSEC_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_MC_XSEC_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_MC_XSEC_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_DRMUJ_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_DRMUJ_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_DRMUJ_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_DRMUJ_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_PROBEQ_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_PROBEQ_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_PROBEQ_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_PROBEQ_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_STAT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_STAT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_STAT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_STAT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_STAT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_STAT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_STAT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_STAT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN"))
  { 
  if((m_data->weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN != 0) && (m_data->weight_leptonSF != 0)  && std::isfinite(m_data->weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN) && std::isfinite(m_data->weight_leptonSF))   m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_ID_UP"))
  { 
  if((m_data->weight_photonSF_ID_UP != 0) && (m_data->weight_photonSF != 0)  && std::isfinite(m_data->weight_photonSF_ID_UP) && std::isfinite(m_data->weight_photonSF))   m_eventWeight = m_eventWeight*m_data->weight_photonSF_ID_UP/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_ID_DOWN"))
  { 
  if((m_data->weight_photonSF_ID_DOWN != 0) && (m_data->weight_photonSF != 0)  && std::isfinite(m_data->weight_photonSF_ID_DOWN) && std::isfinite(m_data->weight_photonSF))   m_eventWeight = m_eventWeight*m_data->weight_photonSF_ID_DOWN/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_effIso_UP"))
  { 
  if((m_data->weight_photonSF_effIso_UP != 0) && (m_data->weight_photonSF != 0)  && std::isfinite(m_data->weight_photonSF_effIso_UP) && std::isfinite(m_data->weight_photonSF))   m_eventWeight = m_eventWeight*m_data->weight_photonSF_effIso_UP/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_effIso_DOWN"))
  { 
  if((m_data->weight_photonSF_effIso_DOWN != 0) && (m_data->weight_photonSF != 0)  && std::isfinite(m_data->weight_photonSF_effIso_DOWN) && std::isfinite(m_data->weight_photonSF))   m_eventWeight = m_eventWeight*m_data->weight_photonSF_effIso_DOWN/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_Trigger_UNCERT_UP"))
  { 
  if((m_data->weight_photonSF_Trigger_UNCERT_UP != 0) && (m_data->weight_photonSF != 0)  && std::isfinite(m_data->weight_photonSF_Trigger_UNCERT_UP) && std::isfinite(m_data->weight_photonSF))   m_eventWeight = m_eventWeight*m_data->weight_photonSF_Trigger_UNCERT_UP/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_Trigger_UNCERT_DOWN"))
  { 
  if((m_data->weight_photonSF_Trigger_UNCERT_DOWN != 0) && (m_data->weight_photonSF != 0)  && std::isfinite(m_data->weight_photonSF_Trigger_UNCERT_DOWN) && std::isfinite(m_data->weight_photonSF))   m_eventWeight = m_eventWeight*m_data->weight_photonSF_Trigger_UNCERT_DOWN/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_jvt_UP"))
  { 
  if((m_data->weight_jvt_UP != 0) && (m_data->weight_jvt != 0)  && std::isfinite(m_data->weight_jvt_UP) && std::isfinite(m_data->weight_jvt))   m_eventWeight = m_eventWeight*m_data->weight_jvt_UP/m_data->weight_jvt; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_jvt_DOWN"))
  { 
  if((m_data->weight_jvt_DOWN != 0) && (m_data->weight_jvt != 0)  && std::isfinite(m_data->weight_jvt_DOWN) && std::isfinite(m_data->weight_jvt))   m_eventWeight = m_eventWeight*m_data->weight_jvt_DOWN/m_data->weight_jvt; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_B_up"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_bTagSF_DL1r_Continuous_eigenvars_B_up->at(additionalFlagForWeight_index) != 0) && (m_data->weight_bTagSF_DL1r_Continuous != 0) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous_eigenvars_B_up->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous))   m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_B_up->at(additionalFlagForWeight_index)/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_C_up"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_bTagSF_DL1r_Continuous_eigenvars_C_up->at(additionalFlagForWeight_index) != 0) && (m_data->weight_bTagSF_DL1r_Continuous != 0) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous_eigenvars_C_up->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous))   m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_C_up->at(additionalFlagForWeight_index)/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_Light_up"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_bTagSF_DL1r_Continuous_eigenvars_Light_up->at(additionalFlagForWeight_index) != 0) && (m_data->weight_bTagSF_DL1r_Continuous != 0) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous_eigenvars_Light_up->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous))   m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_Light_up->at(additionalFlagForWeight_index)/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_B_down"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_bTagSF_DL1r_Continuous_eigenvars_B_down->at(additionalFlagForWeight_index) != 0) && (m_data->weight_bTagSF_DL1r_Continuous != 0) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous_eigenvars_B_down->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous))   m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_B_down->at(additionalFlagForWeight_index)/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_C_down"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_bTagSF_DL1r_Continuous_eigenvars_C_down->at(additionalFlagForWeight_index) != 0) && (m_data->weight_bTagSF_DL1r_Continuous != 0) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous_eigenvars_C_down->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous))   m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_C_down->at(additionalFlagForWeight_index)/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_Light_down"))
  { 
  if(additionalFlagForWeight_index != 9999 && (m_data->weight_bTagSF_DL1r_Continuous_eigenvars_Light_down->at(additionalFlagForWeight_index) != 0) && (m_data->weight_bTagSF_DL1r_Continuous != 0) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous_eigenvars_Light_down->at(additionalFlagForWeight_index)) && std::isfinite(m_data->weight_bTagSF_DL1r_Continuous))   m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_Light_down->at(additionalFlagForWeight_index)/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
//  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "efakeSF_Up"))
//  { 
// if((m_data->efakeSF_Up != 0) && (m_data->efakeSF != 0) && std::isfinite(m_data->efakeSF_Up) && std::isfinite(m_data->efakeSF))    m_eventWeight = m_eventWeight*m_data->efakeSF_Up/m_data->efakeSF; 
//  } 
//  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "efakeSF_Down"))
//  { 
// if((m_data->efakeSF_Down != 0) && (m_data->efakeSF != 0) && std::isfinite(m_data->efakeSF_Down) && std::isfinite(m_data->efakeSF))    m_eventWeight = m_eventWeight*m_data->efakeSF_Down/m_data->efakeSF; 
//  } 
//  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "hfakeSF_Up"))
//  { 
// if((m_data->hfakeSF_Up != 0) && (m_data->hfakeSF != 0) && std::isfinite(m_data->hfakeSF_Up) && std::isfinite(m_data->hfakeSF))    m_eventWeight = m_eventWeight*m_data->hfakeSF_Up/m_data->hfakeSF; 
//  } 
//  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "hfakeSF_Down"))
//  { 
// if((m_data->hfakeSF_Down != 0) && (m_data->hfakeSF != 0) && std::isfinite(m_data->hfakeSF_Down) && std::isfinite(m_data->hfakeSF))    m_eventWeight = m_eventWeight*m_data->hfakeSF_Down/m_data->hfakeSF; 
//  } 
} 
