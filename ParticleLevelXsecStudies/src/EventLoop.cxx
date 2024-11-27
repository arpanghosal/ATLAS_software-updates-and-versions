#include "include/EventLoop.h"
#include <iostream>
#include <stdexcept>
#include "TTreeIndex.h"
#include "include/Log.h"

EventLoop::EventLoop() {
 // nothing to do here
}

// function to check whther ttree exists or not
bool check_valid_chain(const TString& filename, const TString& tree_name){
  auto chain = new TChain(tree_name);
  if (chain->Add(filename) != 1) {
    std::cerr << "Error: could not open file " << filename << " or tree " << tree_name << " does not exist." << std::endl;
    return false;
  }
  const auto num_entries = chain->GetEntries();
  return num_entries != 0;
}

void EventLoop::initialize() {
 log_s(3,"INFO", "entering EventLoop::initialize()");
 // create an instance of the TChain class
 //TODO
 // there is a hack here in next 5 lines. be careful about it
 TString treename_with_namecycle = treeName + ";2";
 m_chain = new TChain(treename_with_namecycle);
 bool valid_chain = false;

 // loop through the input files and add them to the chain
 // if the particlelevel tree file provided separately or not
 if(treeName=="particleLevel" && m_particlelevel_file_provided_separately){
   valid_chain = check_valid_chain(inputFiles_particle.at(0), treename_with_namecycle); // FIXME: doesn't look like this function works
   if(! valid_chain){
     treename_with_namecycle = treeName + ";1";
     m_chain = new TChain(treeName);
   }

   std::cout<<"Particle level tree should be taken from the following files: "<<std::endl;
   for(auto inputFile : inputFiles_particle) {
     m_chain->Add(inputFile);
     std::cout << "Added file: " << inputFile << std::endl;
   }
 }
 else{
   valid_chain = check_valid_chain(inputFiles.at(0), treename_with_namecycle); // FIXME: doesn't look like this function works
   if(! valid_chain){
     treename_with_namecycle = treeName + ";1";
     m_chain = new TChain(treeName);
   }
   std::cout<<"Reco level tree should be taken from the following files: "<<std::endl;
   for(auto inputFile : inputFiles) {
     m_chain->Add(inputFile);
     std::cout << "Added file: " << inputFile << std::endl;
   }
 }
 
   

 // create an instance of the Data class. Here the variables
 // are linked with the tree using the SetBranchAddressmethod
 if(treeName != "particleLevel") m_data = new Data(m_chain);

 // need to initialize particle level tree as well
 std::cout<<" treename " << treeName<<std::endl;
 if(treeName == "particleLevel"){
  m_particleLevelTree = new ParticleLevelTree(m_chain);
 }

 // initialise the algorithms
 for(auto algorithm : algorithms) {

   if(treeName != "particleLevel") {
     algorithm->initialize_nominal(m_data);
     if(!for_mc) algorithm->p_isMC = false;
     if(efake_cuts) algorithm->turnon_efakecuts(); // only needed for reco samples
     if(hfake_cuts) algorithm->turnon_hfakecuts();
     if(nominal_photon_cuts) algorithm->turnon_nominalPhotonCuts();
     if(sample_tty_LO_dec) algorithm->turnon_ttyDec();
     //if(sample_tty_NLO_prod) algorithm->ttyProd_event;
     if(sample_tty_NLO_prod) algorithm->turnon_ttyProd();
     // set which Neural network CR to use
     if(use_CR_tty_prod) algorithm->is_CR_tty_prod = true;
     if(use_CR_tty_dec) algorithm->is_CR_tty_dec = true;
     if(use_CR_fakes) algorithm->is_CR_fakes = true;
     if(use_CR_gamma) algorithm->is_CR_gamma = true;
     if(use_muR_muF_pdf){
       algorithm->use_muR_muF_pdf = true;
       algorithm->event_norm_index = this->event_norm_index;
       algorithm->mc_weight_index = this->mc_weight_index;
     }
   }

   if(treeName == "particleLevel")
   {
     algorithm->initialize_particle(m_particleLevelTree);
     if(use_muR_muF_pdf){
       algorithm->use_muR_muF_pdf = true;
       algorithm->event_norm_index = this->event_norm_index;
       algorithm->mc_weight_index = this->mc_weight_index;
     }
   } 
 }

 log_s(3,"INFO", "exiting EventLoop::initialize()");
}

void EventLoop::execute() {
  log_s(3,"INFO", "entering EventLoop::execute()");
  if(!m_chain) {
    throw std::runtime_error("Calling execute while the event loop was not initialized.");
  }
  std::cout<<"total entries : "<<m_chain->GetEntries()<<std::endl;

  // here we do the actual event loop
  for(int i=0; i<m_chain->GetEntries(); ++i) {
    // event number printout
    if(i%10000==0) {
      std::cout << "Event " << i << std::endl;
    }

    // read the data for i-th event
    m_chain->GetEntry(i);

    // execute all the algorithms attached to this event loop
    if(treeName == "particleLevel"){
      for(const auto& algorithm : algorithms) {
        //algorithm->p_sampleWeight = m_sampleWeight;
        //algorithm->p_isMC = m_isMC;
        algorithm->execute_particle();
        algorithm->additionalFlagForWeight = objectSysInWeight;
        algorithm->additionalFlagForWeight_index = objectSysInWeight_index;

      }
    }
    else{
      for(const auto& algorithm: algorithms){
        algorithm->execute_nominal();
        algorithm->additionalFlagForWeight = objectSysInWeight;
        algorithm->additionalFlagForWeight_index = objectSysInWeight_index;

      }
    }

  }

  log_s(3,"INFO", "exiting EventLoop::execute()");
}

void EventLoop::initialize_nominal_particle() {
  log_s(3,"INFO","entering EventLoop::initialize_nominal_particle() ");
  // create an instance of the TChain class
  m_chain_particle = new TChain("particleLevel");
  m_chain_nominal = new TChain("nominal");
  // loop through the input files and add them to the chain
  if (!m_particlelevel_file_provided_separately){ 
    std::cout<< " particle and reco trees should be taken from the following files"<<std::endl;
    for(auto inputFile : inputFiles) {
      m_chain_nominal->Add(inputFile);
      m_chain_particle->Add(inputFile);
      std::cout << "Added file: " << inputFile << std::endl;
    }
  }

  // if particle level files provided separately
  if(m_particlelevel_file_provided_separately){
    std::cout<< " particle trees should be taken from the following files"<<std::endl;
    for(auto inputFile : inputFiles_particle) {
       m_chain_particle->Add(inputFile);
       std::cout << "Added file: " << inputFile << std::endl;
    }
    std::cout<< " reco trees should be taken from the following files"<<std::endl;
    for(auto inputFile : inputFiles) {
      m_chain_nominal->Add(inputFile);
      std::cout << "Added file: " << inputFile << std::endl;
    }

  }

  m_data = new Data(m_chain_nominal);
  m_particleLevelTree = new ParticleLevelTree(m_chain_particle);

  // initialize tree in the algorithms
  for (auto algorithm: algorithms){
    algorithm->initialize_nominal(m_data);
    algorithm->initialize_particle(m_particleLevelTree);
    // set event weight for obj systematic
    algorithm->additionalFlagForWeight = objectSysInWeight;
    algorithm->additionalFlagForWeight_index = objectSysInWeight_index;

    if(use_muR_muF_pdf){
      algorithm->use_muR_muF_pdf = true;
      algorithm->event_norm_index = this->event_norm_index;
      algorithm->mc_weight_index = this->mc_weight_index;
    }
    if(!for_mc) algorithm->p_isMC = false;
    if(efake_cuts) algorithm->turnon_efakecuts(); // only needed for reco samples
    if(hfake_cuts) algorithm->turnon_hfakecuts();
    if(nominal_photon_cuts) algorithm->turnon_nominalPhotonCuts();
    if(sample_tty_LO_dec) algorithm->turnon_ttyDec();
    //if(sample_tty_NLO_prod) algorithm->ttyProd_event;
    if(sample_tty_NLO_prod) algorithm->turnon_ttyProd();
    // set which Neural network CR to use
    if(use_CR_tty_prod) algorithm->is_CR_tty_prod = true;
    if(use_CR_tty_dec) algorithm->is_CR_tty_dec = true;
    if(use_CR_fakes) algorithm->is_CR_fakes = true;
    if(use_CR_gamma) algorithm->is_CR_gamma = true;
  }
  log_s(3,"INFO","exiting EventLoop::initialize_nominal_particle() ");
}

void EventLoop::execute_nominal_particle() {
  log_s(3,"INFO","entering EventLoop::initialize_nominal_particle() ");
  // sanity check. m_chain must not be zero
  if(!m_chain_particle || !m_chain_nominal) {
    throw std::runtime_error("Calling execute while the event loop was not initialized.");
  }
  //log_s(3,form("total entries nominal : %d",m_chain_nominal->GetEntries());
  //log_s(3,"total entries particle : %d",m_chain_particle->GetEntries());
  printf("total entries nominal : %d \n",m_chain_nominal->GetEntries());
  printf("total entries particle : %d \n",m_chain_particle->GetEntries());

  for(const auto &algorithm: algorithms){
    algorithm->execute(m_chain_nominal, m_chain_particle);
  }
  log_s(3,"INFO","exiting EventLoop::initialize_nominal_particle() ");
}
