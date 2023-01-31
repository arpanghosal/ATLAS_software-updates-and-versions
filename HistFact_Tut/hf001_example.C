#include "RooStats/HistFactory/Measurement.h"
#include "RooStats/HistFactory/MakeModelAndMeasurementsFast.h"
#include "TFile.h"
#include "TROOT.h"
 
using namespace RooStats;
using namespace HistFactory;
 
void hf001_example() {
 
 
  std::string InputFile = "./data/example.root";
  // in case the file is not found
  bool bfile = gSystem->AccessPathName(InputFile.c_str());
  if (bfile) {
     std::cout << "Input file is not found - run prepareHistFactory script " << std::endl;
     gROOT->ProcessLine(".! prepareHistFactory .");
     bfile = gSystem->AccessPathName(InputFile.c_str());
     if (bfile) {
        std::cout << "Still no " << InputFile << ", giving up.\n";
        exit(1);
     }
  }
 
  // Create the measurement
  std::cout<<"\n\n --- CHECKPOINT 1 ---starting with measurements \n"<<std::endl;
  Measurement meas("meas", "meas");
 
  std::cout<<"\n\n --- CHECKPOINT 2 ---makng output folder and setting params \n"<<std::endl;
  meas.SetOutputFilePrefix( "./results/example_UsingC" );
  meas.SetPOI( "SigXsecOverSM" );
  meas.AddConstantParam("alpha_syst1");
  meas.AddConstantParam("Lumi");
 
  std::cout<<"\n\n --- CHECKPOINT 3 ---setting np's \n"<<std::endl;
  meas.SetLumi( 1.0 );
  meas.SetLumiRelErr( 0.10 );
  meas.SetExportOnly( false );
  meas.SetBinHigh( 2 );
 
  // Create a channel
  std::cout<<"\n\n --- CHECKPOINT 4 ---making channels \n"<<std::endl;
 
  Channel chan( "channel1" );
  chan.SetData( "data", InputFile );
  chan.SetStatErrorConfig( 0.05, "Poisson" );
 
  std::cout<<"\n\n --- CHECKPOINT 5 ---channel making done \n"<<std::endl;
 
  // Now, create some samples
 
 
  // Create the signal sample
  std::cout<<"\n\n --- CHECKPOINT 6 ---making signal sample \n"<<std::endl;
  Sample signal( "signal", "signal", InputFile );
  signal.AddOverallSys( "syst1",  0.95, 1.05 );
  signal.AddNormFactor( "SigXsecOverSM", 1, 0, 3 );
  chan.AddSample( signal );
 
  // Background 1
  std::cout<<"\n\n --- CHECKPOINT 7 --- making bkg 1\n"<<std::endl;
  Sample background1( "background1", "background1", InputFile );
  background1.ActivateStatError( "background1_statUncert", InputFile );
  background1.AddOverallSys( "syst2", 0.95, 1.05  );
  chan.AddSample( background1 );
 
 
  // Background 1
  std::cout<<"\n\n --- CHECKPOINT 8 --- making bkg 2\n"<<std::endl;
  Sample background2( "background2", "background2", InputFile );
  background2.ActivateStatError();
  background2.AddOverallSys( "syst3", 0.95, 1.05  );
  chan.AddSample( background2 );
 
 
  std::cout<<"\n\n --- CHECKPOINT 9 --- done with this channel, adding it\n"<<std::endl;
  // Done with this channel
  // Add it to the measurement:
  meas.AddChannel( chan );
 
  std::cout<<"\n\n --- CHECKPOINT 10 ---Collecting histograms \n"<<std::endl;
  // Collect the histograms from their files,
  // print some output,
  meas.CollectHistograms();
  std::cout<<"\n\n --- CHECKPOINT 11 --- printing histograms\n"<<std::endl;
  meas.PrintTree();
  std::cout<<"\n\n --- CHECKPOINT 12 --- performing the measurement\n"<<std::endl;
 
  // One can print XML code to an
  // output directory:
  // meas.PrintXML( "xmlFromCCode", meas.GetOutputFilePrefix() );
 
  // Now, do the measurement
  MakeModelAndMeasurementFast( meas );
  std::cout<<"\n\n --- CHECKPOINT 13 --- \n"<<std::endl;
 
 
}
