
#ifndef CONSTANTS_H
#define CONSTANTS_H


namespace Configs{
  bool do_uncalibrated_jet = false;
  bool do_uncalibrated_jet_ljet = false;
  bool do_uncalibrated_jet_cjet = false;
  bool do_uncalibrated_jet_bjet = false;
  bool do_tty_dec_norm_var = false;
  bool extra_wight_dr = false; // this requires do_tty_dec_norm_var to be true
  bool apply_additional_weight = false;
  double additional_weight= (1.30/1.44);
  // for tty nominal (2->7) 1.30/1.44 weighting factor needs to be applied
  // it is implemented in the lxplus version of the code; please use that for
  // tty(2->7) particle level nominal and H7 template
}

#endif // CONSTANTS_H
