#ifndef EVENTLOOP_H
#define EVENTLOOP_H

#include <vector>
#include <TString.h>
#include <TChain.h>

#include "Data.h"
#include "Algorithm.h"
#include "ParticleLevelTree.h"

class EventLoop {
 public: 
 /**
 * @brief Construct a new Event Loop object
 */
 EventLoop();

 /**
 * @brief Initialize the event loop
 */
 void initialize();
 void initialize_nominal_particle();

 /**
 * @brief Execute the event loop
 */
 void execute();
 void execute_nominal_particle();

 /**
 * @brief list of input ROOT file names
 */
 std::vector<TString> inputFiles;
 // steer whether particle level files are in separate file or not
 bool m_particlelevel_file_provided_separately;
 std::vector<TString> inputFiles_particle;

 /**
 * @brief Name of the TTree instance. Must be same in all files
 */
 TString treeName;

 /**
 * @brief List of algorithms to be executed in the event loop
 */
 std::vector<Algorithm*> algorithms;

 /**
  * efake and hfake cuts
  */
 bool efake_cuts = false;
 bool hfake_cuts = false;
 bool nominal_photon_cuts = false;
 bool for_mc = true;

 /**
  * which systematic in the event weight
  */
 std::string objectSysInWeight = "";
 int objectSysInWeight_index = 9999;


 /**
  * @brief  configure region with neural network variable
  * 
  */
  bool use_CR_tty_prod = false;
  bool use_CR_tty_dec = false;
  bool use_CR_fakes = false;
  bool use_CR_gamma = false;

  /**
   * @brief  which process it is
   * I want to propagate this info from the Sample class, because we don't have this in our tree.
   * and sometimes we need to set proper weight (event norm) for that sample
   * 
   */
  bool sample_tty_NLO_prod = false;
  bool sample_tty_LO_dec = false;

 /**
 * @brief  use different weights for muR, muF and pdf
 * @param use_muR_muF_pdf
 
 */
 bool use_muR_muF_pdf = false;
 int event_norm_index = 9999;
 int mc_weight_index = 9999;

protected:
 /**
 * @brief Instance of the TChain class used to read the data 
 */
 TChain* m_chain  = nullptr;
 TChain* m_chain_particlelevel_provided_separately = nullptr;

 TChain* m_chain_nominal ;
 TChain* m_chain_particle ;

 /**
  * @brief Instance of the data-access class
  */
 Data* m_data = nullptr;
 ParticleLevelTree* m_particleLevelTree = nullptr;

};

#endif
