#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "TString.h"
#include "TH1D.h"
#include "TH2D.h"
#include "Data.h"
#include "ParticleLevelTree.h"
#include "Cut.h"
#include <fstream>

/** some common info
 * reco -- is for reconstruction level
 * part -- is for particle level
 */

class Algorithm {
 public: 
  /**
  * @brief Construct a new Event Loop object
  */
  Algorithm();

  /**
   * @brief destructor
   */
  ~Algorithm();

  /**
  * @brief Initialize the algorithm
  * @param data - pointer to the data-access class instance
  */
  void initialize_nominal(Data* data);
  void initialize_particle(ParticleLevelTree* data);
  void turnon_efakecuts();
  void turnon_hfakecuts();
  void turnon_nominalPhotonCuts();
  void turnon_ttyDec();
  void turnon_ttyProd();

  /**
  * @brief Execute. Here the stuff happens
  */
  void execute();
  void execute(TChain *chain_nominal, TChain *chain_particle);
  void execute_nominal();
  void execute_particle();

  /**
   * is it eljet or mujet channel
   */
  bool is_ejet();
  bool is_mujet();
  bool is_ejet_PL();
  bool is_mujet_PL();
  int num_btagged_jets_PL(double pt_threshold);
  int num_jets_PL(double pt_threshold);

  /**
  * @brief Is the sample data or MC
  */
  bool p_isMC = true;

  /**
   * @brief event weight
   */
  double p_sampleWeight = 1.;

  /**
   * @brief which tree to initialize, nominal or particle
   *
   */
   bool p_isNominal = true;

  // passed nominal or particle
  bool m_doPassedNominal = false;
  bool m_doPassedParticle = false;

  /**
   * @brief Selection cuts implemented using the "Cut" class
   */
  bool is_mu_cut = false;
  Cut cut_mu_min;
  Cut cut_mu_max;
  
  /**
   * @brief histograms
   */
   TH1D* hist_events= nullptr;
   TH1D* hist_event_weights = nullptr;
   //pt
   TH1D* hist_reco_ph_pt_full_weighted = nullptr;
   TH1D* hist_part_ph_pt_full_weighted = nullptr;
   TH2D* h2_ph_pt_reco_part_full_weighted = nullptr;
   TH1D* h1_fout_ph_pt_reco_part_full_weighted = nullptr;
   // eta
   TH1D* hist_reco_ph_eta_full_weighted = nullptr;
   TH1D* hist_part_ph_eta_full_weighted = nullptr;
   TH2D* h2_ph_eta_reco_part_full_weighted = nullptr;
   TH1D* h1_fout_ph_eta_reco_part_full_weighted = nullptr;

   // deltaR(y,l1); l1 is the leading lepton
   TH1D* hist_reco_ph_drphl1_full_weighted = nullptr;
   TH1D* hist_part_ph_drphl1_full_weighted = nullptr;
   TH2D* h2_ph_drphl1_reco_part_full_weighted = nullptr;
   TH1D* h1_fout_ph_drphl1_reco_part_full_weighted = nullptr;


   // min deltaR(y,b); deltaR between the photon and the closest bjet
   TH1D* hist_reco_drphb_full_weighted = nullptr;
   TH1D* hist_part_drphb_full_weighted = nullptr;
   TH2D* h2_drphb_reco_part_full_weighted = nullptr;
   TH1D* h1_fout_drphb_reco_part_full_weighted = nullptr;
   // min deltaR(l,j); min distance between any of the selected lepton and any jet
   TH1D* hist_reco_drlj_full_weighted = nullptr;
   TH1D* hist_part_drlj_full_weighted = nullptr;
   TH2D* h2_drlj_reco_part_full_weighted = nullptr;
   TH1D* h1_fout_drlj_reco_part_full_weighted = nullptr;
   //pt of the leading jet
   TH1D* hist_reco_j1_pt_full_weighted = nullptr;
   TH1D* hist_part_j1_pt_full_weighted = nullptr;
   TH2D* h2_j1_pt_reco_part_full_weighted = nullptr;
   TH1D* h1_fout_j1_pt_reco_part_full_weighted = nullptr;

   TH1D* h1_efficiency= nullptr;
   //TH1D* hist_events_particle = nullptr;
  
   // Only reco level histograms, just for Data/MC comparison
   TH1D* hist_reco_pt_jet = nullptr;
   TH1D* hist_reco_pt_el = nullptr;
   TH1D* hist_reco_pt_mu = nullptr;

   TH1D* hist_reco_eta_el = nullptr;
   TH1D* hist_reco_eta_mu = nullptr;
   TH1D* hist_reco_eta_jet = nullptr;

   TH1D* hist_reco_phi_el = nullptr;
   TH1D* hist_reco_phi_mu = nullptr;

   TH1D* hist_reco_event_met = nullptr;
   TH1D* hist_reco_event_mwt = nullptr;
   TH1D* hist_reco_nbjets = nullptr;
   TH1D* hist_reco_njets = nullptr;
   TH1D* hist_reco_event_ht= nullptr;
   TH1D* hist_reco_mphl= nullptr;

   TH1D* hist_cutflow_reco = nullptr;
   TH1D* hist_cutflow_part = nullptr;
   TH1D* h_reco_pt_ljet = nullptr;
   TH1D* h_reco_pt_cjet = nullptr;
   TH1D* h_reco_pt_bjet = nullptr;


  /**
   * @brief Apply the selection
   *
   * @return true when event passed the selection.
   */
  bool passedSelection_nominal();
  bool passedSelection_particle();

  /**
   * extra cuts
   */
  bool efake_cuts = false;
  bool hfake_cuts = false;
  bool nominal_photon_cuts = false;
  bool ttyDec_event = false;
  bool ttyProd_event = false;
  /**
   * deltaR values
   */
  double reco_deltaR_y_l1 = 0;
  double reco_deltaR_y_l2 = 0;
  double part_deltaR_y_l1 = 0;
  double part_deltaR_y_l2 = 0;
  double reco_mindeltaR_y_bjet= 0;
  double part_mindeltaR_y_bjet= 0;

  /**
   * vars to hold deltaPhi and deltaEta
   */
  
  double reco_deltaPhill = 0;
  double part_deltaPhill = 0;
  double reco_deltaEtall = 0;
  double part_deltaEtall = 0;
  double reco_pt_ll = 0; // pt of the dilepton system
  double part_pt_ll = 0; // pt of the dilepton system

  /**
   * additional weight flag for experimental obj systematics
   */
  std::string additionalFlagForWeight = "";
  int additionalFlagForWeight_index = 9999;

  /**
   * @brief  which region to run over 
   *  let it be configured from the Eventloop
   */
  bool is_CR_tty_prod = false;
  bool is_CR_tty_dec = false;
  bool is_CR_fakes = false;
  bool is_CR_gamma = false;

  /**
  * @brief  for muR, muF, pdf variation
  * 
  */
  bool use_muR_muF_pdf = false;
  int mc_weight_index = 9999;
  int event_norm_index = 9999;


  /**
   * @ total weighted events
   */

 protected:

  /**
   * @brief Evaluate the event weight
   */
  void calculateWeight_nominal();
  void calculateWeight_particle();
  
  /**
   * @brief Fill the histograms
   */
  void fillPlots_nominal();
  void fillPlots_particle();

  /**
  * @brief Instance of the data-access class
  */
  Data* m_data = nullptr;
  ParticleLevelTree* m_particleLevelTree= nullptr;

  /**
   * @brief Total event weight when filling histograms
   */
  double m_eventWeight;

  friend ostream& operator<<(ostream& os, const Algorithm& alg);

};

#endif
