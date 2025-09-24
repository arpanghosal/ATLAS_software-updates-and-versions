#include "Blinder/Blinder.h"
#include "Blinder/BlinderPlotter.h"

#include <iostream>
#include <string>

int main(int /*argc*/, char** /*argv*/) {

  std::cout << "Imagine we have a measurement that has these three results:\n\n";
  //std::cout << "default: 1.25 +0.15 -0.16\n";
  //std::cout << "alternative1: 1.20 +0.15 -0.16\n";
  //std::cout << "alternative2: 1.21 +0.14 -0.13\n";

  // Now we want to blind the mean value
  //const std::string defaultMeas = Blinder::DoubleToPseudoHex(0.808);
  //const std::string alt1Meas = Blinder::DoubleToPseudoHex(0.973);
  //const std::string alt2Meas = Blinder::DoubleToPseudoHex(0.986);
  //const std::string alt3Meas = Blinder::DoubleToPseudoHex(0.961);
  //const std::string alt4Meas = Blinder::DoubleToPseudoHex(0.927);
  //const std::string alt5Meas = Blinder::DoubleToPseudoHex(0.887);

  const std::string defaultMeas = Blinder::DoubleToPseudoHex(0.927);
  const std::string alt1Meas = Blinder::DoubleToPseudoHex(0.973);
  const std::string alt2Meas = Blinder::DoubleToPseudoHex(0.808);
  const std::string alt3Meas = Blinder::DoubleToPseudoHex(0.887);
  const std::string alt4Meas = Blinder::DoubleToPseudoHex(0.961);

  std::cout << "\nBlinded results are:\n";
  //std::cout << "Default: " << defaultMeas << " +0.15 -0.16\n";
  //std::cout << "Alternative1: " << alt1Meas << " +0.15 -0.16\n";
  //std::cout << "Alternative2: " << alt2Meas << " +0.14 -0.13\n";

  // try do decore it now
 // const double origDefault = Blinder::HexToDouble(defaultMeas);
 // const double origAlt1 = Blinder::HexToDouble(alt1Meas);
 // const double origAlt2 = Blinder::HexToDouble(alt2Meas);
 // const double origAlt3 = Blinder::HexToDouble(alt3Meas);

 // std::cout << "\nOriginal values are\n";
 // std::cout << "Default: " << origDefault << " +0.15 -0.16\n";
 // std::cout << "Alternative1: " << origAlt1 << " +0.15 -0.16\n";
 // std::cout << "Alternative2: " << origAlt2 << " +0.14 -0.13\n";

  // now plot it
  Blinder::BlinderPlotter plotter{};

  // add labels
  plotter.SetMainLabel("ATLAS");
  plotter.SetAuxLabel("Internal");

  //plotter.AddDefaultMeasurement(1.25, 0.15, -0.16);
  // can use blinded one instead
  //plotter.AddDefaultMeasurementBlind(defaultMeas, 0.217, -0.198);
  //plotter.AddAlternativeBlind("Updated_BDT(faulty19vars)", alt1Meas, 0.225, -0.205);
  //plotter.AddAlternativeBlind("Ph_conv_type(lead)", alt2Meas, 0.239, -0.222);
  //plotter.AddAlternativeBlind("EventYields", alt3Meas, 0.240, -0.222);
  //plotter.AddAlternativeBlind("updatedBDT_19Varsbinned", alt4Meas, 0.223, -0.204);
  //plotter.AddAlternativeBlind("nominalBDT_20Varsbinned", alt5Meas, 0.221, -0.201);


  plotter.AddDefaultMeasurementBlind(defaultMeas, 0.223, -0.204);
  plotter.AddAlternativeBlind("BDT_19 (faulty)", alt1Meas, 0.225, -0.205);
  plotter.AddAlternativeBlind("BDT_20 (faulty)", alt2Meas, 0.217, -0.198);
  plotter.AddAlternativeBlind("BDT_20 (corrected)", alt3Meas, 0.221, -0.201);
  plotter.AddAlternativeBlind("EventYields", alt4Meas, 0.240, -0.222);
  plotter.Plot("#Delta #mu", "example.png");

  return 0;
}
