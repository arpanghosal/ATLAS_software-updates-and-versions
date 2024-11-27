#include "include/Algorithm.h"
#include <math.h>
#include "iostream"
#include "TLorentzVector.h"
#include "TTreeIndex.h"
bool debug = false;

double minDeltaR(TLorentzVector ph_4vec, std::vector<TLorentzVector> vec_bjet_4vec_nominal){ // first argument is a TLorentzVec, 2nd argument is vec<TLorentzvec>
  // find all the deltaR s
  std::vector<double> deltaRValues;
  for(auto vec : vec_bjet_4vec_nominal){
    deltaRValues.push_back(ph_4vec.DeltaR(vec));
  }
  auto min_value = *std::min_element(deltaRValues.begin(), deltaRValues.end());
  return min_value;
}

Algorithm::Algorithm() {

  // pt
  float xbin_pt[]= {20, 35, 50, 70, 130, 200, 300}, ybin_pt[]= {20, 35, 50, 70, 130, 200, 300};
  int xbinnumber_pt= sizeof(xbin_pt)/sizeof(float) - 1 , ybinnumber_pt= sizeof(xbin_pt)/sizeof(float) - 1 ;
  // eta
  float xbins_eta[] = {0.0, 0.2, 0.4, 0.6, 0.8, 1.0, 1.2, 1.7, 2.37} , ybins_eta[] = {0.0, 0.2, 0.4, 0.6, 0.8, 1.0, 1.2, 1.7, 2.37} ;
  const int xbinnum_eta = sizeof(xbins_eta)/sizeof(Float_t) - 1, ybinnum_eta = sizeof(ybins_eta)/sizeof(Float_t) - 1;
  // deltaR
  float xbins_dr[] = {0.7,1.1,1.5,1.9,2.3,2.7,3.4} , ybins_dr[] = {0.7,1.1,1.5,1.9,2.3,2.7,3.4};
  const int xbinnum_dr= sizeof(xbins_dr)/sizeof(Float_t) - 1, ybinnum_dr= sizeof(ybins_dr)/sizeof(Float_t) - 1;
  // deltaEta
  float xbins_deta[] = {0.0,0.5,1.0,1.5,2.0,2.5,3.0,4.5} , ybins_deta[] = {0.0,0.5,1.0,1.5,2.0,2.5,3.0,4.5};
  const int xbinnum_deta= sizeof(xbins_deta)/sizeof(Float_t) - 1, ybinnum_deta= sizeof(ybins_deta)/sizeof(Float_t) - 1;
  // deltaPhi
  float xbins_dphi[] = {0.0, 0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.2} , ybins_dphi[] = {0.0, 0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.2};
  const int xbinnum_dphi= sizeof(xbins_dphi)/sizeof(Float_t) - 1, ybinnum_dphi= sizeof(ybins_dphi)/sizeof(Float_t) - 1;
  // pt(l1+l2)
  float xbins_pt2l[] = {0,30,60,90,130,210,420} , ybins_pt2l[] = {0,30,60,90,130,210,420};
  const int xbinnum_pt2l= sizeof(xbins_pt2l)/sizeof(Float_t) - 1, ybinnum_pt2l= sizeof(ybins_pt2l)/sizeof(Float_t) - 1;
  // pt(j1)
  float xbins_ptj1[] = {25,80,140,200,300,450} , ybins_ptj1[] = {25,80,140,200,300,450};
  const int xbinnum_ptj1= sizeof(xbins_ptj1)/sizeof(Float_t) - 1, ybinnum_ptj1= sizeof(ybins_ptj1)/sizeof(Float_t) - 1;

  // Only reco level hists; this is only for Data/MC comparison
  hist_reco_pt_el = new TH1D("hist_reco_pt_el",";P_{T}(el) [GeV]; Events", xbinnumber_pt, xbin_pt);
  hist_reco_pt_mu = new TH1D("hist_reco_pt_mu",";P_{T}(#mu) [GeV]; Events", xbinnumber_pt, xbin_pt);
  hist_reco_eta_el = new TH1D("hist_reco_eta_el",";|#eta(el)|(reco); Events", xbinnum_eta, xbins_eta);
  hist_reco_eta_mu  = new TH1D("hist_reco_eta_mu",";|#eta(#mu)|(reco); Events", xbinnum_eta, xbins_eta);
  hist_reco_phi_el = new TH1D("hist_reco_phi_el",";|#phi(el)|(reco); Events", 20, -4.0, 4.0);
  hist_reco_phi_mu  = new TH1D("hist_reco_phi_mu",";|#phi(#mu)|(reco); Events", 20, -4.0, 4.0);

  hist_reco_event_mll = new TH1D("hist_reco_event_mll",";m_{ll}; Events", 25, 0, 500);
  hist_reco_event_met = new TH1D("hist_reco_event_met",";MET; Events", 25, 0, 500);
  hist_reco_event_mwt = new TH1D("hist_reco_event_mwt",";MWT; Events", 5, 0, 200);
  hist_reco_nbjets = new TH1D("hist_reco_nbjets",";n_{bjets}; Events", 10,0 ,10);
  hist_reco_njets = new TH1D("hist_reco_njets",";n_{jets}; Events", 10,0 ,10);
  hist_reco_event_ht = new TH1D("hist_reco_event_ht",";HT; Events", 12, 0, 1200);
  hist_reco_pt_jet = new TH1D("hist_reco_pt_jet",";P_{T}(jet) [GeV]; Events", xbinnumber_pt, xbin_pt);
  hist_reco_eta_jet = new TH1D("hist_reco_eta_jet",";|#eta(jet)|(reco); Events", xbinnum_eta, xbins_eta);
  hist_reco_mphl= new TH1D("hist_reco_mphl",";m_{#gamma,l}; Events", 30, 0, 300);
  hist_reco_mphll= new TH1D("hist_reco_mphll",";m_{#gamma,l,l}; Events", 40, 0, 400);

  hist_events= new TH1D("hist_events","total number of events passed", 10, 0, 10);
  // Unfolding histograms; reco and particle level histograms
  // ph_pt
  hist_reco_ph_pt_full_weighted= new TH1D("hist_reco_ph_pt_full_weighted",";P_{T}(#gamma) [GeV]; Events", xbinnumber_pt, xbin_pt);
  hist_part_ph_pt_full_weighted= new TH1D("hist_part_ph_pt_full_weighted",";P_{T}(#gamma) [GeV]; Events", xbinnumber_pt, xbin_pt);
  h2_ph_pt_reco_part_full_weighted = new TH2D("h2_ph_pt_reco_part_full_weighted", ";P_{T}(#gamma)(reco) [GeV] ;P_{T}(#gamma)(particle) [GeV]", xbinnumber_pt, xbin_pt, ybinnumber_pt, ybin_pt);
  h1_efficiency = new TH1D("h1_efficiency", ";efficiency;passed reco/passed particle", xbinnumber_pt, xbin_pt);

  // ph_eta
  hist_reco_ph_eta_full_weighted = new TH1D("hist_reco_ph_eta_full_weighted",";|#eta(#gamma)|(reco); Events", xbinnum_eta, xbins_eta);
  hist_part_ph_eta_full_weighted = new TH1D("hist_part_ph_eta_full_weighted",";|#eta(#gamma)|(reco); Events", xbinnum_eta, xbins_eta);
  h2_ph_eta_reco_part_full_weighted = new TH2D("h2_ph_eta_reco_part_full_weighted", ";|#eta(#gamma)|(reco) ;|#eta(#gamma)|(particle) ", xbinnum_eta, xbins_eta, ybinnum_eta, ybins_eta);

  // deltaR(y,l1)
  hist_reco_ph_drphl1_full_weighted = new TH1D("hist_reco_ph_drphl1_full_weighted", ";#Delta R(#gamma,l1); Events", xbinnum_dr, xbins_dr);
  hist_part_ph_drphl1_full_weighted = new TH1D("hist_part_ph_drphl1_full_weighted", ";#Delta R(#gamma,l1); Events", xbinnum_dr, xbins_dr);
  h2_ph_drphl1_reco_part_full_weighted  = new TH2D("h2_ph_drphl1_reco_part_full_weighted","#Delta R(#gamma,l1)(reco); #Delta R(#gamma,l1)(part)", xbinnum_dr, xbins_dr, ybinnum_dr, ybins_dr);

  // deltaR(y,l2)
  hist_reco_ph_drphl2_full_weighted = new TH1D("hist_reco_ph_drphl2_full_weighted", ";#Delta R(#gamma,l2); Events", xbinnum_dr, xbins_dr);
  hist_part_ph_drphl2_full_weighted = new TH1D("hist_part_ph_drphl2_full_weighted", ";#Delta R(#gamma,l2); Events", xbinnum_dr, xbins_dr);
  h2_ph_drphl2_reco_part_full_weighted  = new TH2D("h2_ph_drphl2_reco_part_full_weighted","#Delta R(#gamma,l2)(reco); #Delta R(#gamma,l1)(part)", xbinnum_dr, xbins_dr, ybinnum_dr, ybins_dr);
  
  // deltaR(y,l)
  hist_reco_ph_drphl_full_weighted = new TH1D("hist_reco_ph_drphl_full_weighted", ";min #Delta R(#gamma,l); Events", xbinnum_dr, xbins_dr);
  hist_part_ph_drphl_full_weighted = new TH1D("hist_part_ph_drphl_full_weighted", ";min #Delta R(#gamma,l); Events", xbinnum_dr, xbins_dr);
  h2_ph_drphl_reco_part_full_weighted  = new TH2D("h2_ph_drphl_reco_part_full_weighted","min #Delta R(#gamma,l)(reco); #Delta R(#gamma,l)(part)", xbinnum_dr, xbins_dr, ybinnum_dr, ybins_dr);

//  // min deltaR(y,b)
//  hist_reco_ph_drphb_full_weighted = new TH1D("hist_reco_ph_drphb_full_weighted", ";min #Delta R(#gamma,b); Events", xbinnum_dr, xbins_dr);
//  hist_part_ph_drphb_full_weighted = new TH1D("hist_part_ph_drphb_full_weighted", ";min #Delta R(#gamma,b); Events", xbinnum_dr, xbins_dr);
//  h2_ph_drphb_reco_part_full_weighted  = new TH2D("h2_ph_drphb_reco_part_full_weighted","min #Delta R(#gamma,b)(reco); #Delta R(#gamma,l)(part)", xbinnum_dr, xbins_dr, ybinnum_dr, ybins_dr);
//
  // deltaEta(l,l)
  hist_reco_dEtall_full_weighted = new TH1D("hist_reco_dEtall_full_weighted", ";#Delta #eta (l,l); Events", xbinnum_deta, xbins_deta);
  hist_part_dEtall_full_weighted = new TH1D("hist_part_dEtall_full_weighted", ";#Delta #eta (l,l); Events", xbinnum_deta, xbins_deta);
  h2_dEtall_reco_part_full_weighted  = new TH2D("h2_dEtall_reco_part_full_weighted","#Delta #eta (l,l)(reco); #Delta R(#gamma,l)(part)", xbinnum_deta, xbins_deta, ybinnum_deta, ybins_deta);

  // deltaPhi(l,l)
  hist_reco_dPhill_full_weighted = new TH1D("hist_reco_dPhill_full_weighted", ";#Delta #phi (l,l); Events", xbinnum_dphi, xbins_dphi);
  hist_part_dPhill_full_weighted = new TH1D("hist_part_dPhill_full_weighted", ";#Delta #phi (l,l); Events", xbinnum_dphi, xbins_dphi);
  h2_dPhill_reco_part_full_weighted  = new TH2D("h2_dPhill_reco_part_full_weighted","#Delta #phi (l,l)(reco); #Delta R(#gamma,l)(part)", xbinnum_dphi, xbins_dphi, ybinnum_dphi, ybins_dphi);

  // Pt(l,l)
  hist_reco_Ptll_full_weighted = new TH1D("hist_reco_Ptll_full_weighted", ";PT (l,l); Events", xbinnum_pt2l, xbins_pt2l);
  hist_part_Ptll_full_weighted = new TH1D("hist_part_Ptll_full_weighted", ";PT (l,l); Events", xbinnum_pt2l, xbins_pt2l);
  h2_Ptll_reco_part_full_weighted  = new TH2D("h2_Ptll_reco_part_full_weighted","PT (l,l)(reco); #Delta R(#gamma,l)(part)", xbinnum_pt2l, xbins_pt2l, ybinnum_pt2l, ybins_pt2l);
  
  // leading jet_pt
  hist_reco_j1_pt_full_weighted= new TH1D("hist_reco_j1_pt_full_weighted",";P_{T}(leading jet) [GeV]; Events", xbinnum_ptj1, xbins_ptj1);
  hist_part_j1_pt_full_weighted= new TH1D("hist_part_j1_pt_full_weighted",";P_{T}(leading jet) [GeV]; Events", xbinnum_ptj1, xbins_ptj1);
  h2_j1_pt_reco_part_full_weighted = new TH2D("h2_j1_pt_reco_part_full_weighted", ";P_{T}(leading jet)(reco) [GeV] ;P_{T}(leading jet)(particle) [GeV]", xbinnum_ptj1, xbins_ptj1, ybinnum_ptj1, ybins_ptj1);

}

void Algorithm::initialize_nominal(Data* data) {
 m_data = data;
}
void Algorithm::initialize_particle(ParticleLevelTree* data) {
  m_particleLevelTree = data;
}

void Algorithm::execute_nominal() {

  // apply selection. Exit if didn't pass
  if(!passedSelection_nominal()) return;
  this->m_doPassedNominal = true;

  // calculate the event weight
  calculateWeight_nominal();

  if(efake_cuts){
    m_eventWeight = m_eventWeight*m_data->efakeSF;
    if(debug)std::cout<<"applied efake sf"<<std::endl;
  }
  if(hfake_cuts){
    m_eventWeight = m_eventWeight*m_data->hfakeSF;
    if(debug)std::cout<<"applied hfake sf"<<std::endl;
  }
  if(ttyDec_event){
    m_eventWeight = m_eventWeight*1.972;
    if(debug)std::cout<<"applied tty dec k-factor"<<std::endl;
  }
  if(debug)std::cout<<"event weight before filling the histogram: "<<m_eventWeight<<std::endl;

  // fill the plots
  fillPlots_nominal();
}

void Algorithm::execute_particle() {

// apply selection. Exit if didn't pass
  if(!passedSelection_particle()) return;
  this->m_doPassedParticle = true;

// calculate the event weight
  calculateWeight_particle();

  // fill the plots
  fillPlots_particle();
}

bool Algorithm::passedSelection_nominal() {
  if(debug) std::cout<<"in Algorithm::passedSelection_nominal()"<<std::endl;
  TLorentzVector el0_4vec;
  TLorentzVector el1_4vec;
  TLorentzVector mu0_4vec;
  TLorentzVector mu1_4vec;
  TLorentzVector ph_4vec;
  // efake cuts
  if(efake_cuts){
    if(!(m_data->ph_id_tight->at(m_data->ph_good_index->at(0)) ) ) return false;
    if(!(m_data->ph_iso_FCT->at(m_data->ph_good_index->at(0)) )  )return false;
    if(!(m_data->ph_true_category->at(0) == 20 || m_data->ph_true_category->at(0) == 21)) return false;
    if(debug) std::cout<<"===INFO::  efake cuts applied"<<std::endl;
  }
  if(nominal_photon_cuts){
    if(!(m_data->ph_id_tight->at(m_data->ph_good_index->at(0)) )  )return false;
    if(!(m_data->ph_iso_FCT->at(m_data->ph_good_index->at(0)) )  )return false;
    //if(m_data->ph_true_category->at(0) == 20 || m_data->ph_true_category->at(0) == 21) return false;
    //if(m_data->ph_true_category->at(0) == 10) return false;
    if(!(m_data->ph_true_category->at(0) < 10)) return false; // ph_true_category cut
    if(debug) std::cout<<"===INFO::  nominal cuts applied"<<std::endl;
  }
  // hfake cuts
  if(hfake_cuts){
    if(!(m_data->ph_id_tight->at(m_data->ph_good_index->at(0)) )  )return false;
    if(!(m_data->ph_iso_FCT->at(m_data->ph_good_index->at(0)) )  )return false;
    if(!(m_data->ph_true_category->at(0) == 10)) return false;
    if(debug) std::cout<<"===INFO::  hfake cuts applied"<<std::endl;
  }

  if(m_data->ee_2015 || m_data->ee_2016 || m_data->ee_2017 || m_data->ee_2018){
    el0_4vec.SetPtEtaPhiE(m_data->el_pt->at(0), m_data->el_eta->at(0), m_data->el_phi->at(0), m_data->el_e->at(0));
    el1_4vec.SetPtEtaPhiE(m_data->el_pt->at(1), m_data->el_eta->at(1), m_data->el_phi->at(1), m_data->el_e->at(1));
    ph_4vec.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));
    //eta cut
    for(int i=0; i<2; i++) {
      if (!((fabs(m_data->el_eta->at(i)) < 1.37 || fabs(m_data->el_eta->at(i)) > 1.52) &&
            fabs(m_data->el_eta->at(i) < 2.47)))
        return false;
    }
    //both electron should have opposite sign
    if((m_data->el_charge->at(0)) == (m_data->el_charge->at(1))) return false;
    // m(l,l)>15 GeV
    if(!(m_data->event_mll > 15000) ) return false;
    // m(l,l) not in [85-95]
    if(!((m_data->event_mll < 85000) || (m_data->event_mll > 95000) ) ) return false;
    // m(l,l,y) not in [85-95]
    if(!((m_data->ph_mllph->at(0) < 85000) || (m_data->ph_mllph->at(0) > 95000) ) ) return false;
    //jet cut
    if(!(m_data->event_njets >= 2)) return false;
    if(!(m_data->event_nbjets85 >= 1)) return false;
    // met cut
    if(!(m_data->met_met > 30000)) return false;
    // DeltaR(l,y) > 0.4
    if(!(m_data->ph_drlph_closest->at(0) > 0.7) ) return false;

    // calculate and store deltaR here
    reco_deltaR_y_l1 = el0_4vec.DeltaR(ph_4vec); 
    reco_deltaR_y_l2 = el1_4vec.DeltaR(ph_4vec); 
    // calculate and store deltaEta here
    reco_deltaEtall = fabs(m_data->el_eta->at(0) - m_data->el_eta->at(1)); 
    reco_deltaPhill = el0_4vec.DeltaPhi(el1_4vec); 
    // calculate and store pt(ll) here
    reco_pt_ll = (el0_4vec+el1_4vec).Pt();

    return true;
  }
  if(m_data->emu_2015 || m_data->emu_2016 || m_data->emu_2017 || m_data->emu_2018){
    el0_4vec.SetPtEtaPhiE(m_data->el_pt->at(0), m_data->el_eta->at(0), m_data->el_phi->at(0), m_data->el_e->at(0));
    mu0_4vec.SetPtEtaPhiE(m_data->mu_pt->at(0), m_data->mu_eta->at(0), m_data->mu_phi->at(0), m_data->mu_e->at(0));
    ph_4vec.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));
    if( !((fabs(m_data->el_eta->at(0)) < 1.37 || fabs(m_data->el_eta->at(0))> 1.52) && fabs(m_data->el_eta->at(0) < 2.47))) return false;

    //both electron should have opposite sign
    if((m_data->el_charge->at(0)) == (m_data->mu_charge->at(0))) return false;
    // m(l,l)>15 GeV
    if(!(m_data->event_mll > 15000) ) return false;
    //jet cut
    if(!(m_data->event_njets >= 2)) return false;
    if(!(m_data->event_nbjets85 >= 1)) return false;
    // met cut
    if(!(m_data->met_met > 30000)) return false;
    // DeltaR(l,y) > 0.4
    if(!(m_data->ph_drlph_closest->at(0) > 0.7) ) return false;

    // calculate and store deltaR here
    if(m_data->el_pt->at(0) > m_data->mu_pt->at(0)){
      reco_deltaR_y_l1 = el0_4vec.DeltaR(ph_4vec); 
      reco_deltaR_y_l2 = mu0_4vec.DeltaR(ph_4vec); 
    }
    else{
      reco_deltaR_y_l1 = mu0_4vec.DeltaR(ph_4vec); 
      reco_deltaR_y_l2 = el0_4vec.DeltaR(ph_4vec); 
    }
    // calculate and store deltaEta here
    reco_deltaEtall = fabs(m_data->el_eta->at(0) - m_data->mu_eta->at(0)); 
    reco_deltaPhill = el0_4vec.DeltaPhi(mu0_4vec); 
    // calculate and store pt(ll) here
    reco_pt_ll = (el0_4vec+mu0_4vec).Pt();

    return true;
  }
  if(m_data->mumu_2015 || m_data->mumu_2016 || m_data->mumu_2017 || m_data->mumu_2018){
    mu0_4vec.SetPtEtaPhiE(m_data->mu_pt->at(0), m_data->mu_eta->at(0), m_data->mu_phi->at(0), m_data->mu_e->at(0));
    mu1_4vec.SetPtEtaPhiE(m_data->mu_pt->at(1), m_data->mu_eta->at(1), m_data->mu_phi->at(1), m_data->mu_e->at(1));
    ph_4vec.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));

    // opposite sign cut
    if((m_data->mu_charge->at(0)) == (m_data->mu_charge->at(1))) return false;
    // m(l,l)>15 GeV
    if(!(m_data->event_mll > 15000) ) return false;
    // m(l,l) not in [85-95]
    if(!((m_data->event_mll < 85000) || (m_data->event_mll > 95000) ) ) return false;
    // m(l,l,y) not in [85-95]
    if(!((m_data->ph_mllph->at(0) < 85000) || (m_data->ph_mllph->at(0) > 95000) ) ) return false;
    //jet cut
    if(!(m_data->event_njets >= 2)) return false;
    if(!(m_data->event_nbjets85 >= 1)) return false;
    // met cut
    if(!(m_data->met_met > 30000)) return false;
    // DeltaR(l,y) > 0.4
    if(!(m_data->ph_drlph_closest->at(0) > 0.7) ) return false;

    // calculate and store deltaR here
    reco_deltaR_y_l1 = mu0_4vec.DeltaR(ph_4vec); 
    reco_deltaR_y_l2 = mu1_4vec.DeltaR(ph_4vec); 

    // calculate and store deltaEta here
    reco_deltaEtall = fabs(m_data->mu_eta->at(0) - m_data->mu_eta->at(1)); 
    reco_deltaPhill = mu0_4vec.DeltaPhi(mu1_4vec); 
    // calcualte and store pt(ll) here
    reco_pt_ll = (mu0_4vec+mu1_4vec).Pt();

    return true;
  } // for mumu loop 
  return false;
} // for Algorithm::passed_nominal() loop

bool Algorithm::passedSelection_particle() {
  // passed all the cuts
  TLorentzVector el0_4vec;
  TLorentzVector el1_4vec;
  TLorentzVector mu0_4vec;
  TLorentzVector mu1_4vec;
  TLorentzVector ph_4vec;

  //TLorentzVector jet0_4vec;
  //TLorentzVector jet1_4vec;
  //jet0_4vec.SetPtEtaPhiE(m_particleLevelTree->jet_pt->at(0), m_particleLevelTree->jet_eta->at(0), m_particleLevelTree->jet_phi->at(0), m_particleLevelTree->jet_e->at(0));
  //jet1_4vec.SetPtEtaPhiE(m_particleLevelTree->jet_pt->at(1), m_particleLevelTree->jet_eta->at(1), m_particleLevelTree->jet_phi->at(1), m_particleLevelTree->jet_e->at(1));
  if(m_particleLevelTree->PL_ee){
    el0_4vec.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(0), m_particleLevelTree->el_eta->at(0), m_particleLevelTree->el_phi->at(0), m_particleLevelTree->el_e->at(0));
    el1_4vec.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(1), m_particleLevelTree->el_eta->at(1), m_particleLevelTree->el_phi->at(1), m_particleLevelTree->el_e->at(1));
    ph_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));
    //eta cut
    for(int i=0; i<2; i++) {
      if (!((fabs(m_particleLevelTree->el_eta->at(i)) < 1.37 || fabs(m_particleLevelTree->el_eta->at(i)) > 1.52) &&
            fabs(m_particleLevelTree->el_eta->at(i) < 2.47)))
        return false;
    }
    //both electron should have opposite sign
    if((m_particleLevelTree->el_charge->at(0)) == (m_particleLevelTree->el_charge->at(1))) return false;
    // m(l,l)>15 GeV
    if(!((el0_4vec+el1_4vec).M()>15000)) return false;
    //jet cut
    if(!(m_particleLevelTree->jet_pt->size() >= 2)) return false;
    if(!(m_particleLevelTree->jet_nGhosts_bHadron->size() >= 1)) return false;
    // met cut
    //if(!(m_particleLevelTree->met_met > 30000)) return false;
    // DeltaR(l,y) > 0.4
    if( !( (el0_4vec.DeltaR(ph_4vec) > 0.7) && (el1_4vec.DeltaR(ph_4vec) > 0.7) ) ) {
      return false;
    }
    part_deltaR_y_l1 = el0_4vec.DeltaR(ph_4vec); 
    part_deltaR_y_l2 = el1_4vec.DeltaR(ph_4vec); 

    // calculate and store deltaEta here
    part_deltaEtall = fabs(m_particleLevelTree->el_eta->at(0) - m_particleLevelTree->el_eta->at(1)); 
    part_deltaPhill = el0_4vec.DeltaPhi(el1_4vec); 

    // pt(l,l)
    part_pt_ll = (el0_4vec+el1_4vec).Pt();

    return true;
  }
  if(m_particleLevelTree->PL_emu){
    el0_4vec.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(0), m_particleLevelTree->el_eta->at(0), m_particleLevelTree->el_phi->at(0), m_particleLevelTree->el_e->at(0));
    mu0_4vec.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(0), m_particleLevelTree->mu_eta->at(0), m_particleLevelTree->mu_phi->at(0), m_particleLevelTree->mu_e->at(0));
    ph_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));
    if( !((fabs(m_particleLevelTree->el_eta->at(0)) < 1.37 || fabs(m_particleLevelTree->el_eta->at(0))> 1.52) && fabs(m_particleLevelTree->el_eta->at(0) < 2.47))) return false;

    //both electron should have opposite sign
    if((m_particleLevelTree->el_charge->at(0)) == (m_particleLevelTree->mu_charge->at(0))) return false;
    // m(l,l)>15 GeV
    if(!((el0_4vec+mu0_4vec).M()>15000)) return false;
    //njet cut
    if(!(m_particleLevelTree->jet_pt->size() >= 2)) return false;
    if(!(m_particleLevelTree->jet_nGhosts_bHadron->size() >= 1)) return false;
    // DeltaR(l,y) cut
    if( !((el0_4vec.DeltaR(ph_4vec) >= 0.7) && (mu0_4vec.DeltaR(ph_4vec) >= 0.7) ) ){
      if(debug) std::cout<<" ==== [WARNING emu deltaR 0.4 overlap] "<<std::endl;
      return false;
    }
    if(m_particleLevelTree->el_pt->at(0) > m_particleLevelTree->mu_pt->at(0)){
      part_deltaR_y_l1 = el0_4vec.DeltaR(ph_4vec); 
      part_deltaR_y_l2 = mu0_4vec.DeltaR(ph_4vec); 
    }
    else{
      part_deltaR_y_l1 = mu0_4vec.DeltaR(ph_4vec); 
      part_deltaR_y_l2 = el0_4vec.DeltaR(ph_4vec); 
    }

    // calculate and store deltaEta and deltaPhi here
    part_deltaEtall = fabs(m_particleLevelTree->el_eta->at(0) - m_particleLevelTree->mu_eta->at(0)); 
    part_deltaPhill = el0_4vec.DeltaPhi(mu0_4vec); 
    // pt(l,l)
    part_pt_ll = (el0_4vec+mu0_4vec).Pt();

    return true;
  }
  if(m_particleLevelTree->PL_mumu){
    mu0_4vec.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(0), m_particleLevelTree->mu_eta->at(0), m_particleLevelTree->mu_phi->at(0), m_particleLevelTree->mu_e->at(0));
    mu1_4vec.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(1), m_particleLevelTree->mu_eta->at(1), m_particleLevelTree->mu_phi->at(1), m_particleLevelTree->mu_e->at(1));
    ph_4vec.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));

    // opposite sign cut
    if((m_particleLevelTree->mu_charge->at(0)) == (m_particleLevelTree->mu_charge->at(1))) return false;
    // m(l,l)>15 GeV
    if(!((mu0_4vec+mu1_4vec).M()>15000)) return false;
    // njet cut
    if(!(m_particleLevelTree->jet_pt->size() >= 2)) return false;
    if(!(m_particleLevelTree->jet_nGhosts_bHadron->size() >= 1)) return false;
    // DeltaR(l,y) 0.4 cut
    if( !( (mu0_4vec.DeltaR(ph_4vec) >= 0.7) && (mu1_4vec.DeltaR(ph_4vec) >= 0.7) ) ){
      if(debug) std::cout<<" ==== [WARNING (mu, y ) deltaR 0.4 overlap] "<<std::endl;
      return false;
    }
    part_deltaR_y_l1 = mu0_4vec.DeltaR(ph_4vec); 
    part_deltaR_y_l2 = mu1_4vec.DeltaR(ph_4vec); 

    // calculate and store deltaEta and deltaPhi here
    part_deltaEtall = fabs(m_particleLevelTree->mu_eta->at(0) - m_particleLevelTree->mu_eta->at(1)); 
    part_deltaPhill = mu0_4vec.DeltaPhi(mu1_4vec); 
    // pt(l,l)
    part_pt_ll = (mu0_4vec+mu1_4vec).Pt();

    return true;
  }
  return false;
}

void Algorithm::fillPlots_nominal() {
  // fill for ee, mumu, emu
  if(m_data->ee_2015 ||m_data->ee_2016 || m_data->ee_2017 || m_data->ee_2018){
     hist_reco_pt_el->Fill(m_data->el_pt->at(0)/1000,m_eventWeight);
     hist_reco_pt_el->Fill(m_data->el_pt->at(1)/1000,m_eventWeight); 
     hist_reco_eta_el->Fill(m_data->el_eta->at(0));
     hist_reco_eta_el->Fill(m_data->el_eta->at(1)); 
     hist_reco_phi_el->Fill(m_data->el_phi->at(0));
     hist_reco_phi_el->Fill(m_data->el_phi->at(1)); 
  }
  if(m_data->mumu_2015 ||m_data->mumu_2016 || m_data->mumu_2017 || m_data->mumu_2018){
    hist_reco_pt_mu->Fill(m_data->mu_pt->at(0)/1000,m_eventWeight);
    hist_reco_pt_mu->Fill(m_data->mu_pt->at(1)/1000,m_eventWeight); 
    hist_reco_eta_mu->Fill(m_data->mu_eta->at(0));
    hist_reco_eta_mu->Fill(m_data->mu_eta->at(1)); 
    hist_reco_phi_mu->Fill(m_data->mu_phi->at(0));
    hist_reco_phi_mu->Fill(m_data->mu_phi->at(1)); 
  }
  if(m_data->emu_2015 ||m_data->emu_2016 || m_data->emu_2017 || m_data->emu_2018){
    hist_reco_pt_el->Fill(m_data->el_pt->at(0)/1000,m_eventWeight); 
    hist_reco_pt_mu->Fill(m_data->mu_pt->at(0)/1000,m_eventWeight); 
    hist_reco_eta_el->Fill(m_data->el_eta->at(0)); 
    hist_reco_eta_mu->Fill(m_data->mu_eta->at(0)); 
    hist_reco_phi_el->Fill(m_data->el_phi->at(0)); 
    hist_reco_phi_mu->Fill(m_data->mu_phi->at(0)); 
  }
  // event_mll
  this->hist_reco_event_mll->Fill(m_data->event_mll/1000, m_eventWeight);
  // event_mphl
  this->hist_reco_mphl->Fill(m_data->ph_mlph_closest->at(0)/1000, m_eventWeight);
  // event_mphll
  for(int i=0; i<m_data->ph_mllph->size(); i++){
    this->hist_reco_mphll->Fill(m_data->ph_mllph->at(i)/1000, m_eventWeight);
  }
  // met
  this->hist_reco_event_met->Fill(m_data->met_met/1000, m_eventWeight);
  // mt
  this->hist_reco_event_mwt->Fill(m_data->event_mwt/1000, m_eventWeight);
  // nbjet
  this->hist_reco_nbjets->Fill(m_data->event_nbjets85, m_eventWeight);
  // njet
  this->hist_reco_njets->Fill(m_data->event_njets, m_eventWeight);
  // HT
  this->hist_reco_event_ht->Fill(m_data->event_HT/1000, m_eventWeight);
  // jet
  for(int i=0; i<m_data->event_njets; i++){
    hist_reco_pt_jet->Fill(m_data->jet_pt->at(i)/1000, m_eventWeight);
    hist_reco_eta_jet->Fill(m_data->jet_eta->at(i), m_eventWeight);
  }
  hist_events->Fill(5, m_eventWeight);
  hist_reco_ph_pt_full_weighted->Fill(m_data->ph_pt->at(0)/1000, m_eventWeight);
  hist_reco_ph_eta_full_weighted->Fill(fabs(m_data->ph_eta->at(0)), m_eventWeight);
  //deltaR(y,l1)
  hist_reco_ph_drphl1_full_weighted->Fill(reco_deltaR_y_l1, m_eventWeight); 
  //deltaR(y,l2)
  hist_reco_ph_drphl2_full_weighted->Fill(reco_deltaR_y_l2, m_eventWeight); 
  //min deltaR(y,l)
  if(reco_deltaR_y_l1 < reco_deltaR_y_l2){
    hist_reco_ph_drphl_full_weighted->Fill(reco_deltaR_y_l1, m_eventWeight); 
  }
  else hist_reco_ph_drphl_full_weighted->Fill(reco_deltaR_y_l2, m_eventWeight);
  // leading jet pt
  hist_reco_j1_pt_full_weighted->Fill(m_data->jet_pt->at(0)/1000, m_eventWeight);
  // pt(l,l)
  hist_reco_Ptll_full_weighted->Fill(reco_pt_ll/1000, m_eventWeight);
  // deltaEta(l,l)
  hist_reco_dEtall_full_weighted->Fill(reco_deltaEtall, m_eventWeight);
  // deltaPhi(l,l)
  hist_reco_dPhill_full_weighted->Fill(reco_deltaPhill, m_eventWeight);

//  // min deltaR(y,b)
//  std::vector<TLorentzVector> vec_bjet_4vec;
//  TLorentzVector ph_4vec;
//  // loop over all the jets; find the btag jets and fill the vector containing the bjets
//  for(int i=0; i<m_data->event_njets; i++){
//    if(m_data->jet_isbtagged_DL1r_85->at(i)){
//      if(debug) std:cout<<"index of the jet which is b-tagged: "<<i<<std::endl;
//        TLorentzVector bjet_4vec;
//        bjet_4vec.SetPtEtaPhiE(m_data->jet_pt->at(i), m_data->jet_eta->at(i), m_data->jet_phi->at(i), m_data->jet_e->at(i));
//      	vec_bjet_4vec.push_back(bjet_4vec);
//    }
//  }
//  // calcualate min deltaR(y,b)
//  reco_mindeltaR_y_bjet = minDeltaR(ph_4vec, vec_bjet_4vec);
//  hist_reco_ph_drphb_full_weighted->Fill(reco_mindeltaR_y_bjet, m_eventWeight);
}

void Algorithm::fillPlots_particle(){
  //if(pass_reco_level)hist_events_reco->Fill(9);
  //if(pass_particle_level)hist_events_particle->Fill(1);
  hist_events->Fill(2, m_eventWeight);
  hist_part_ph_pt_full_weighted->Fill(m_particleLevelTree->ph_pt->at(0)/1000, m_eventWeight);
  hist_part_ph_eta_full_weighted->Fill(fabs(m_particleLevelTree->ph_eta->at(0)), m_eventWeight);
  //deltaR(y,l1)
  hist_part_ph_drphl1_full_weighted->Fill(part_deltaR_y_l1, m_eventWeight); 
  //deltaR(y,l2)
  hist_part_ph_drphl2_full_weighted->Fill(part_deltaR_y_l2, m_eventWeight); 
  //min deltaR(y,l)
  if(part_deltaR_y_l1 < part_deltaR_y_l2){
    hist_part_ph_drphl_full_weighted->Fill(part_deltaR_y_l1, m_eventWeight); 
  }
  else hist_part_ph_drphl_full_weighted->Fill(part_deltaR_y_l2, m_eventWeight);
  // leading jet pt
  hist_part_j1_pt_full_weighted->Fill(m_particleLevelTree->jet_pt->at(0)/1000, m_eventWeight);

  // pt(l,l)
  hist_part_Ptll_full_weighted->Fill(part_pt_ll/1000, m_eventWeight);
  // deltaEta(l,l)
  hist_part_dEtall_full_weighted->Fill(part_deltaEtall, m_eventWeight);
  // deltaPhi(l,l)
  hist_part_dPhill_full_weighted->Fill(part_deltaPhill, m_eventWeight);


//  // min deltaR(y,b)
//  std::vector<TLorentzVector> vec_bjet_4vec;
//  TLorentzVector ph_4vec;
//  // loop over all the jets; find the btag jets and fill the vector containing the bjets
//  std::cout<<"is it here 1"<<std::endl;
//  std::cout<<"size of the jets in the particle level: "<<m_particleLevelTree->jet_pt->size()<<std::endl;
//  for(int i=0; i<m_particleLevelTree->jet_pt->size(); i++){
//  std::cout<<"is it here 2"<<std::endl;
//    if(m_particleLevelTree->jet_nGhosts_bHadron->at(i)){
//  std::cout<<"is it here 3"<<std::endl;
//      if(debug) std:cout<<"index of the jet which is b-tagged: "<<i<<std::endl;
//  std::cout<<"is it here  4"<<std::endl;
//        TLorentzVector bjet_4vec;
//        bjet_4vec.SetPtEtaPhiE(m_particleLevelTree->jet_pt->at(i), m_particleLevelTree->jet_eta->at(i), m_particleLevelTree->jet_phi->at(i), m_particleLevelTree->jet_e->at(i));
//      	vec_bjet_4vec.push_back(bjet_4vec);
//    }
//  }
//  // calcualate min deltaR(y,b)
//  part_mindeltaR_y_bjet = minDeltaR(ph_4vec, vec_bjet_4vec);
//  hist_part_ph_drphb_full_weighted->Fill(part_mindeltaR_y_bjet, m_eventWeight);
}



void Algorithm::execute(TChain *chain_nominal, TChain *chain_particle) {
  if(debug) std::cout<<"in Algorithm::execute(TChain *chain_nominal, TChain *chain_particle)"<<std::endl;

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

  // passed reco and paricle entries; needed for efficiency calculation
  int passed_particle_events = 0;
  int passed_reco_events = 0;
  // here we do the actual event loop
  for(int i=0; i<chain_particle->GetEntries(); ++i) {

    // event number printout
    if(i%1000==0) {
      std::cout << "Event " << i << std::endl;
    }

    // read the data for i-th event
    chain_particle->GetEntry(i);
    UInt_t part_runNumber = m_particleLevelTree->runNumber;
    ULong64_t part_evtNumber = m_particleLevelTree->eventNumber;
    bool found_part_level = false;
    bool found_reco_level = false;
    // value ph_pt
    double tmp_ph_pt_reco = 0;
    double tmp_ph_pt_part = 0;
    double tmp_j1_pt_reco = 0;
    double tmp_j1_pt_part = 0;

    double tmp_ph_eta_reco = 0;
    double tmp_ph_eta_part = 0;
    double tmp_reco_deltaR_y_l1 = 0;
    double tmp_reco_deltaR_y_l2 = 0;
    double tmp_reco_deltaEtall = 0;
    double tmp_reco_deltaPhill = 0;
    double tmp_part_deltaR_y_l1 = 0;
    double tmp_part_deltaR_y_l2 = 0;
    double tmp_part_deltaEtall = 0;
    double tmp_part_deltaPhill = 0;

    double tmp_reco_ptll = 0;
    double tmp_part_ptll = 0;

    int nBytesRead = chain_nominal->GetEntryWithIndex(part_runNumber, part_evtNumber);
    // check for this event and run number in particle level
    // execute particle event corresponding to reco
    if(nBytesRead >= 0) {
      chain_nominal->GetEntryWithIndex(part_runNumber, part_evtNumber);
      if(debug) std::cout << "matched events: part eventNumber: " << m_particleLevelTree->eventNumber<< "  part runNumber: " << m_particleLevelTree->runNumber<<" reco eventNumber: " <<part_evtNumber<< "  reco runNumber: " << part_runNumber
                << std::endl;
      found_reco_level = this->passedSelection_nominal();
      // execute all the algorithms attached to this event loop
      chain_particle->GetEntryWithIndex(part_runNumber, part_evtNumber);
      if(found_reco_level) {
        this->execute_particle();
        tmp_ph_pt_part = m_particleLevelTree->ph_pt->at(0)/1000;
        tmp_j1_pt_part = m_particleLevelTree->jet_pt->at(0)/1000;
        tmp_ph_eta_part = m_particleLevelTree->ph_eta->at(0);
        // calculation of detaR
        TLorentzVector el0_4vec_part;
        TLorentzVector el1_4vec_part;
        TLorentzVector mu0_4vec_part;
        TLorentzVector mu1_4vec_part;
        TLorentzVector ph_4vec_part;
        if(m_particleLevelTree->PL_ee){
          el0_4vec_part.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(0), m_particleLevelTree->el_eta->at(0), m_particleLevelTree->el_phi->at(0), m_particleLevelTree->el_e->at(0));
          el1_4vec_part.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(1), m_particleLevelTree->el_eta->at(1), m_particleLevelTree->el_phi->at(1), m_particleLevelTree->el_e->at(1));
        }

        if(m_particleLevelTree->PL_mumu){
          mu0_4vec_part.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(0), m_particleLevelTree->mu_eta->at(0), m_particleLevelTree->mu_phi->at(0), m_particleLevelTree->mu_e->at(0));
          mu1_4vec_part.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(1), m_particleLevelTree->mu_eta->at(1), m_particleLevelTree->mu_phi->at(1), m_particleLevelTree->mu_e->at(1));

        }
        if(m_particleLevelTree->PL_emu){
          el0_4vec_part.SetPtEtaPhiE(m_particleLevelTree->el_pt->at(0), m_particleLevelTree->el_eta->at(0), m_particleLevelTree->el_phi->at(0), m_particleLevelTree->el_e->at(0));
          mu0_4vec_part.SetPtEtaPhiE(m_particleLevelTree->mu_pt->at(0), m_particleLevelTree->mu_eta->at(0), m_particleLevelTree->mu_phi->at(0), m_particleLevelTree->mu_e->at(0));
        }
        ph_4vec_part.SetPtEtaPhiE(m_particleLevelTree->ph_pt->at(0), m_particleLevelTree->ph_eta->at(0), m_particleLevelTree->ph_phi->at(0), m_particleLevelTree->ph_e->at(0));

       // calculate and store deltaR here
       tmp_part_deltaR_y_l1 = el0_4vec_part.DeltaR(ph_4vec_part); 
       tmp_part_deltaR_y_l2 = el1_4vec_part.DeltaR(ph_4vec_part); 
       // calculate and store deltaEta here
       if(m_particleLevelTree->PL_ee){
         tmp_part_deltaEtall = fabs(m_particleLevelTree->el_eta->at(0) - m_particleLevelTree->el_eta->at(1)); 
         tmp_part_deltaPhill = el0_4vec_part.DeltaPhi(el1_4vec_part); 
         tmp_part_ptll = (el0_4vec_part + el1_4vec_part).Pt();
       }
       if(m_particleLevelTree->PL_emu){
         tmp_part_deltaEtall = fabs(m_particleLevelTree->el_eta->at(0) - m_particleLevelTree->mu_eta->at(0)); 
         tmp_part_deltaPhill = el0_4vec_part.DeltaPhi(mu0_4vec_part); 
         tmp_part_ptll = (el0_4vec_part + mu0_4vec_part).Pt();
       }
       if(m_particleLevelTree->PL_mumu){
         tmp_part_deltaEtall = fabs(m_particleLevelTree->mu_eta->at(0) - m_particleLevelTree->mu_eta->at(1)); 
         tmp_part_deltaPhill = mu0_4vec_part.DeltaPhi(mu1_4vec_part); 
         tmp_part_ptll = (mu0_4vec_part + mu1_4vec_part).Pt();
       }


        // tree lev
        ++passed_particle_events;
      }
      found_part_level = this->passedSelection_particle();
      if(found_part_level && found_reco_level){
        chain_nominal->GetEntryWithIndex(part_runNumber, part_evtNumber);
        this->execute_nominal();
        tmp_ph_pt_reco = m_data->ph_pt->at(0)/1000;
        tmp_j1_pt_reco = m_data->jet_pt->at(0)/1000;
        tmp_ph_eta_reco = m_data->ph_eta->at(0);
        h2_ph_pt_reco_part_full_weighted->Fill(tmp_ph_pt_reco,tmp_ph_pt_part, m_eventWeight);
        h2_ph_eta_reco_part_full_weighted->Fill(fabs(tmp_ph_eta_reco),fabs(tmp_ph_eta_part), m_eventWeight);

        // calculation of detaR
        TLorentzVector el0_4vec_reco;
        TLorentzVector el1_4vec_reco;
        TLorentzVector mu0_4vec_reco;
        TLorentzVector mu1_4vec_reco;
        TLorentzVector ph_4vec_reco;

        if(m_data->ee_2015 || m_data->ee_2016 || m_data->ee_2017 || m_data->ee_2018){
          el0_4vec_reco.SetPtEtaPhiE(m_data->el_pt->at(0), m_data->el_eta->at(0), m_data->el_phi->at(0), m_data->el_e->at(0));
          el1_4vec_reco.SetPtEtaPhiE(m_data->el_pt->at(1), m_data->el_eta->at(1), m_data->el_phi->at(1), m_data->el_e->at(1));
        }
       if(m_data->emu_2015 || m_data->emu_2016 || m_data->emu_2017 || m_data->emu_2018){
         el0_4vec_reco.SetPtEtaPhiE(m_data->el_pt->at(0), m_data->el_eta->at(0), m_data->el_phi->at(0), m_data->el_e->at(0));
         mu0_4vec_reco.SetPtEtaPhiE(m_data->mu_pt->at(0), m_data->mu_eta->at(0), m_data->mu_phi->at(0), m_data->mu_e->at(0));
       }
       if(m_data->mumu_2015 || m_data->mumu_2016 || m_data->mumu_2017 || m_data->mumu_2018){
         mu0_4vec_reco.SetPtEtaPhiE(m_data->mu_pt->at(0), m_data->mu_eta->at(0), m_data->mu_phi->at(0), m_data->mu_e->at(0));
         mu1_4vec_reco.SetPtEtaPhiE(m_data->mu_pt->at(1), m_data->mu_eta->at(1), m_data->mu_phi->at(1), m_data->mu_e->at(1));
       }

       ph_4vec_reco.SetPtEtaPhiE(m_data->ph_pt->at(0), m_data->ph_eta->at(0), m_data->ph_phi->at(0), m_data->ph_e->at(0));

       // calculate and store deltaR here
       tmp_reco_deltaR_y_l1 = el0_4vec_reco.DeltaR(ph_4vec_reco); 
       tmp_reco_deltaR_y_l2 = el1_4vec_reco.DeltaR(ph_4vec_reco); 
       // calculate and store deltaEta here
       if(m_data->ee_2015 || m_data->ee_2016 || m_data->ee_2017 || m_data->ee_2018){
         tmp_reco_deltaEtall = fabs(m_data->el_eta->at(0) - m_data->el_eta->at(1)); 
         tmp_reco_deltaPhill = el0_4vec_reco.DeltaPhi(el1_4vec_reco); 
         tmp_reco_ptll = (el0_4vec_reco + el1_4vec_reco).Pt();
       }
       if(m_data->emu_2015 || m_data->emu_2016 || m_data->emu_2017 || m_data->emu_2018){
         tmp_reco_deltaEtall = fabs(m_data->el_eta->at(0) - m_data->mu_eta->at(0)); 
         tmp_reco_deltaPhill = el0_4vec_reco.DeltaPhi(mu0_4vec_reco); 
         tmp_reco_ptll = (el0_4vec_reco + mu0_4vec_reco).Pt();
       }
       if(m_data->mumu_2015 || m_data->mumu_2016 || m_data->mumu_2017 || m_data->mumu_2018){
         tmp_reco_deltaEtall = fabs(m_data->mu_eta->at(0) - m_data->mu_eta->at(1)); 
         tmp_reco_deltaPhill = mu0_4vec_reco.DeltaPhi(mu1_4vec_reco); 
         tmp_reco_ptll = (mu0_4vec_reco + mu1_4vec_reco).Pt();
       }

        // dletaR(y,l2)
        h2_ph_drphl1_reco_part_full_weighted->Fill(tmp_reco_deltaR_y_l1,tmp_part_deltaR_y_l1, m_eventWeight);  
        // dletaR(y,l1)
        h2_ph_drphl2_reco_part_full_weighted->Fill(tmp_reco_deltaR_y_l2,tmp_part_deltaR_y_l2, m_eventWeight);  
        // min deltaR(y,l)
        if(reco_deltaR_y_l1 < reco_deltaR_y_l2){
          h2_ph_drphl_reco_part_full_weighted->Fill(tmp_reco_deltaR_y_l1, tmp_part_deltaR_y_l1, m_eventWeight);  
        }
        else h2_ph_drphl_reco_part_full_weighted->Fill(tmp_reco_deltaR_y_l2, tmp_part_deltaR_y_l2, m_eventWeight);  
       // min deltaR(y,bjet)
       //h2_ph_drphb_reco_part_full_weighted->Fill(reco_mindeltaR_y_bjet, part_mindeltaR_y_bjet);

       // pt of leading jet
       h2_j1_pt_reco_part_full_weighted->Fill(tmp_j1_pt_reco, tmp_j1_pt_part, m_eventWeight);
       // deltaEta(l,l)
       h2_dEtall_reco_part_full_weighted->Fill(tmp_reco_deltaEtall, tmp_part_deltaEtall);
       // deltaEta(l,l)
       h2_dPhill_reco_part_full_weighted->Fill(tmp_reco_deltaPhill, tmp_part_deltaPhill);
       // pt(l,l
       h2_Ptll_reco_part_full_weighted->Fill(tmp_reco_ptll/1000, tmp_part_ptll/1000);

        ++passed_reco_events;
      }
    }

  }
}

void Algorithm::turnon_efakecuts() {
  efake_cuts = true;
}

void Algorithm::turnon_hfakecuts() {
  hfake_cuts = true;

}
void Algorithm::turnon_nominalPhotonCuts() {
  nominal_photon_cuts = true;
}
void Algorithm::turnon_ttyDec() {
    ttyDec_event = true;
}

bool Algorithm::is_ejet(){
  if(m_data->el_pt->size() > 0) return true;
  else return false;
}
bool Algorithm::is_mujet(){
  if(m_data->mu_pt->size() > 0) return true;
  else return false;
}

void Algorithm::calculateWeight_particle() {
  // apply the sample weight
  m_eventWeight = p_sampleWeight;

  // apply the MC weight, if requested
  m_eventWeight = 1;
  m_eventWeight = m_particleLevelTree->weight_mc*m_particleLevelTree->weight_pileup*m_particleLevelTree->event_norm*m_particleLevelTree->event_lumi; // efake and hadron fake SF not included

}

void Algorithm::calculateWeight_nominal(){
  // apply the sample weight 
  m_eventWeight = p_sampleWeight; 
  // apply the MC weight, if requested 
  m_eventWeight = 1; 
  if(!p_isMC) return; 
    m_eventWeight = m_data->weight_mc*m_data->weight_pileup*m_data->weight_leptonSF*m_data->weight_photonSF*m_data->weight_jvt*m_data->event_norm*m_data->event_lumi*m_data->weight_bTagSF_DL1r_85; 
  if(additionalFlagForWeight == ""){ 
  } 
  if(additionalFlagForWeight == "") return; // don't execute the below ones if not needed 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_pileup_UP"))
  { 
    std::cout<<"========= WARNING weight_pileup_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_pileup_UP/m_data->weight_pileup; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_pileup_DOWN"))
  { 
    std::cout<<"========= WARNING weight_pileup_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_pileup_DOWN/m_data->weight_pileup; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Trigger_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_Trigger_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Trigger_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Trigger_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_Trigger_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Trigger_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Reco_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_Reco_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Reco_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Reco_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_Reco_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Reco_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_ID_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_ID_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_ID_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_ID_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_ID_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_ID_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Isol_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_Isol_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Isol_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_Isol_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_Isol_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_Isol_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Reco_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_ID_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_ejet()) && (additionalFlagForWeight == "weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_EL_SF_SIMPLIFIED_Iso_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Trigger_STAT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Trigger_STAT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Trigger_STAT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Trigger_STAT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Trigger_STAT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Trigger_STAT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Trigger_SYST_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Trigger_SYST_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Trigger_SYST_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Trigger_SYST_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Trigger_SYST_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Trigger_SYST_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_STAT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_STAT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_STAT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_STAT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_STAT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_STAT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_STAT_LOWPT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_STAT_LOWPT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_BKG_FRACTION_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_BKG_FRACTION_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_FIT_MODEL_LOWPT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_LUMI_UNCERT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_LUMI_UNCERT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MATCHING_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_MATCHING_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MATCHING_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MATCHING_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_MATCHING_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MATCHING_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MATCHING_LOWPT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MC_XSEC_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_MC_XSEC_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MC_XSEC_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_MC_XSEC_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_PT_DEPENDENCY_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_QCD_TEMPLATE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_SUPRESSION_SCALE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_SYS_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_SYS_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_SYS_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_SYS_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_SYS_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_SYS_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_TRUTH_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_TRUTH_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_TRUTH_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_TRUTH_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_TRUTH_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_TRUTH_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_ID_TRUTH_LOWPT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_STAT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_STAT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_STAT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_STAT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_STAT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_STAT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_BKG_FRACTION_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_BKG_FRACTION_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_LUMI_UNCERT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_MC_XSEC_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_MC_XSEC_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_MC_XSEC_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_MC_XSEC_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_QCD_TEMPLATE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_SUPRESSION_SCALE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_MLLWINDOW_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_MLLWINDOW_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_DRMUJ_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_DRMUJ_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_DRMUJ_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_DRMUJ_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_PROBEQ_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_PROBEQ_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_PROBEQ_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_PROBEQ_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_Isol_SHERPA_POWHEG_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_STAT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_STAT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_STAT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_STAT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_STAT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_STAT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_BKG_FRACTION_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_LUMI_UNCERT_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_MC_XSEC_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_MC_XSEC_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_QCD_TEMPLATE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_UP/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (is_mujet()) && (additionalFlagForWeight == "weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN"))
  { 
    std::cout<<"========= WARNING weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonSF_MU_SF_TTVA_SUPRESSION_SCALE_DOWN/m_data->weight_leptonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_ID_UP"))
  { 
    std::cout<<"========= WARNING weight_photonSF_ID_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_photonSF_ID_UP/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_ID_DOWN"))
  { 
    std::cout<<"========= WARNING weight_photonSF_ID_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_photonSF_ID_DOWN/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_effIso_UP"))
  { 
    std::cout<<"========= WARNING weight_photonSF_effIso_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_photonSF_effIso_UP/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_effIso_DOWN"))
  { 
    std::cout<<"========= WARNING weight_photonSF_effIso_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_photonSF_effIso_DOWN/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_Trigger_UNCERT_UP"))
  { 
    std::cout<<"========= WARNING weight_photonSF_Trigger_UNCERT_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_photonSF_Trigger_UNCERT_UP/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_photonSF_Trigger_UNCERT_DOWN"))
  { 
    std::cout<<"========= WARNING weight_photonSF_Trigger_UNCERT_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_photonSF_Trigger_UNCERT_DOWN/m_data->weight_photonSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_jvt_UP"))
  { 
    std::cout<<"========= WARNING weight_jvt_UP used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_jvt_UP/m_data->weight_jvt; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_jvt_DOWN"))
  { 
    std::cout<<"========= WARNING weight_jvt_DOWN used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_jvt_DOWN/m_data->weight_jvt; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_eigenvars_B_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_eigenvars_B_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_eigenvars_B_up/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_eigenvars_C_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_eigenvars_C_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_eigenvars_C_up/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_eigenvars_Light_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_eigenvars_Light_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_eigenvars_Light_up/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_eigenvars_B_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_eigenvars_B_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_eigenvars_B_down/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_eigenvars_C_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_eigenvars_C_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_eigenvars_C_down/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_eigenvars_Light_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_eigenvars_Light_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_eigenvars_Light_down/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_extrapolation_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_extrapolation_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_extrapolation_up/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_extrapolation_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_extrapolation_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_extrapolation_down/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_extrapolation_from_charm_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_extrapolation_from_charm_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_extrapolation_from_charm_up/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_85_extrapolation_from_charm_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_85_extrapolation_from_charm_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_85_extrapolation_from_charm_down/m_data->weight_bTagSF_DL1r_85; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_eigenvars_B_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_eigenvars_B_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_eigenvars_B_up/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_eigenvars_C_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_eigenvars_C_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_eigenvars_C_up/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_eigenvars_Light_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_eigenvars_Light_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_eigenvars_Light_up/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_eigenvars_B_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_eigenvars_B_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_eigenvars_B_down/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_eigenvars_C_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_eigenvars_C_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_eigenvars_C_down/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_eigenvars_Light_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_eigenvars_Light_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_eigenvars_Light_down/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_extrapolation_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_extrapolation_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_extrapolation_up/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_extrapolation_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_extrapolation_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_extrapolation_down/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_extrapolation_from_charm_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_extrapolation_from_charm_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_extrapolation_from_charm_up/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_77_extrapolation_from_charm_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_77_extrapolation_from_charm_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_77_extrapolation_from_charm_down/m_data->weight_bTagSF_DL1r_77; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_eigenvars_B_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_eigenvars_B_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_eigenvars_B_up/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_eigenvars_C_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_eigenvars_C_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_eigenvars_C_up/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_eigenvars_Light_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_eigenvars_Light_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_eigenvars_Light_up/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_eigenvars_B_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_eigenvars_B_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_eigenvars_B_down/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_eigenvars_C_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_eigenvars_C_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_eigenvars_C_down/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_eigenvars_Light_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_eigenvars_Light_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_eigenvars_Light_down/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_extrapolation_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_extrapolation_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_extrapolation_up/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_extrapolation_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_extrapolation_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_extrapolation_down/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_extrapolation_from_charm_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_extrapolation_from_charm_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_extrapolation_from_charm_up/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_70_extrapolation_from_charm_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_70_extrapolation_from_charm_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_70_extrapolation_from_charm_down/m_data->weight_bTagSF_DL1r_70; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_B_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_Continuous_eigenvars_B_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_B_up/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_C_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_Continuous_eigenvars_C_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_C_up/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_Light_up"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_Continuous_eigenvars_Light_up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_Light_up/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_B_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_Continuous_eigenvars_B_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_B_down/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_C_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_Continuous_eigenvars_C_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_C_down/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_bTagSF_DL1r_Continuous_eigenvars_Light_down"))
  { 
    std::cout<<"========= WARNING weight_bTagSF_DL1r_Continuous_eigenvars_Light_down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_bTagSF_DL1r_Continuous_eigenvars_Light_down/m_data->weight_bTagSF_DL1r_Continuous; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "efakeSF_Up"))
  { 
    std::cout<<"========= WARNING efakeSF_Up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->efakeSF_Up/m_data->efakeSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "efakeSF_Down"))
  { 
    std::cout<<"========= WARNING efakeSF_Down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->efakeSF_Down/m_data->efakeSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "hfakeSF_Up"))
  { 
    std::cout<<"========= WARNING hfakeSF_Up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->hfakeSF_Up/m_data->hfakeSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "hfakeSF_Down"))
  { 
    std::cout<<"========= WARNING hfakeSF_Down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->hfakeSF_Down/m_data->hfakeSF; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonFake_Up"))
  { 
    std::cout<<"========= WARNING weight_leptonFake_Up used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonFake_Up/m_data->weight_leptonFake; 
  } 
  if( (additionalFlagForWeight != "") && (additionalFlagForWeight == "weight_leptonFake_Down"))
  { 
    std::cout<<"========= WARNING weight_leptonFake_Down used for event weight calculation ==============="<<std::endl; 
    m_eventWeight = m_eventWeight*m_data->weight_leptonFake_Down/m_data->weight_leptonFake; 
  } 
} 
