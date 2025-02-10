# this works only for "Reco" subdirectory

import argparse
import ROOT

debug = False 
apply_variable_weight_in_bins = False

class AddNormalization:
  def __init__(self, rootfile, histo_list):
    self.rootfilename = rootfile
    self.histo_list = histo_list
    self.outputfilename = ""
    self.file = ROOT.TFile(self.rootfilename)
    self.histo_obj=[]
    for histo in histo_list:# get the histograms from the root file and store them into a list
      self.histo_obj.append(self.file.Get("Reco/{}".format(histo)))

    self.histo_obj_up = []
    self.histo_obj_down = []
    for histo in self.histo_obj: # create up and down histograms by cloning
      self.histo_obj_up.append( histo.Clone())
      self.histo_obj_down.append(histo.Clone())

    self.norm_by = 0.0 # normalize by 

  def set_norm_value(self, norm):
    self.norm_by = norm

  def set_output_file_prefix(self, name):
    self.outputfilename = name

  def normalize(self, norm):
    norms=[20, 20, 20, 20, 20, 20, 40] # for tty_dec_norm 
    for index in range(0, len(self.histo_obj)):
      if "hist_reco_ph_drphl1_full_weighted" in self.histo_obj[index].GetName(): # treatment for tty_dec norm factor
        print(">>> Info:: applying slightly different weight for the {} \n".format(self.histo_obj[index].GetName()))
        # Check if the norms list has the same length as the number of bins
        if len(norms) != self.histo_obj[index].GetNbinsX():
            print("Error: Number of normalization values does not match number of bins! histogram contains {} bins \n".format(self.histo_obj[index].GetNbinsX()))
            return

        for bin_index in range(1, self.histo_obj[index].GetNbinsX() + 1):  # bin counting in ROOT starts from 1
            # Get the content for the current bin
            bin_content = self.histo_obj[index].GetBinContent(bin_index)

            # Get the normalization for the current bin
            norm = norms[bin_index - 1]

            # Calculate the new values for the bin content
            bin_content_up = bin_content + bin_content * norm / 100
            bin_content_down = bin_content - bin_content * norm / 100

            # Set the new values to the bins in the up and down histograms
            self.histo_obj_up[index].SetBinContent(bin_index, bin_content_up)
            self.histo_obj_down[index].SetBinContent(bin_index, bin_content_down)

      else:
        #total bin integral
        integral = 0
        integral = self.histo_obj[index].Integral()
        desired_integral_up  = 0
        desired_integral_down  = 0
        desired_integral_up = integral + integral*norm/100
        desired_integral_down = integral - integral*norm/100
        # scaling factor
        if(integral ==0):
          print("integral is 0 for histo obj: {}".format(self.histo_obj[index]))
        else:
          scale_up_by = desired_integral_up/integral
          scale_down_by = desired_integral_down/integral
          if(debug): print("scale up by: {} \n".format(scale_up_by))
          if(debug): print("scale down by: {} \n".format(scale_down_by))
          self.histo_obj_up[index].Scale(scale_up_by)
          self.histo_obj_down[index].Scale(scale_down_by)

  # create new rootfiles and update
  def save_in_rootfile(self):
    self.normalize(self.norm_by)# calling normalize function
    name_up = self.outputfilename+"_NormVar_Up.root"
    name_down = self.outputfilename+"_NormVar_Down.root"
    file_up = ROOT.TFile(name_up, "RECREATE")
    file_down = ROOT.TFile(name_down, "RECREATE")
    # get the directory object
    directory = self.file.Get("Reco")
    file_up.mkdir("Reco")
    obj_up = file_up.Get("Reco")
    file_down.mkdir("Reco")
    obj_down = file_down.Get("Reco")
    for key in directory.GetListOfKeys(): # iterate over the list of keys
      key_name = key.GetName() # get name of the key
      if(debug): print("key: {} \n".format(key_name)) 
      obj = directory.Get("{}".format(key_name)) # get directory
      if key_name in self.histo_list: # if the histogram object exists in histo list
        if(debug): print("key:{} \n".format(key_name))
        for histo in self.histo_obj_up: # overwrite the histogram object 
          if key_name in histo.GetName():
            if(debug): print ("checking whether overwriting right hist keyname: {0}, histo: {1} \n".format(key_name, histo))
            obj_up.WriteObject(histo, "{}".format(key_name), "overwrite")

        for histo in self.histo_obj_down: # overwrite the histogram object 
          if key_name in histo.GetName():
            if(debug): print ("checking whether overwriting right hist keyname: {0}, histo: {1} \n".format(key_name, hisot))
            obj_down.WriteObject(histo, "{}".format(key_name), "overwrite")
        #obj_up.WriteObject(self.histo_obj_up, "{}".format(key_name), "overwrite")
        #obj_down.WriteObject(self.histo_obj_down, "{}".format(key_name), "overwrite")
      else:
        obj_up.WriteObject(obj, "{}".format(key_name))
        obj_down.WriteObject(obj, "{}".format(key_name))


if __name__=='__main__':
  # add normalization to a test.root file and in test_hist histogram and save as test_normalized.root
  parser = argparse.ArgumentParser()
  parser.add_argument("--rootfile", type = str, help="name of the rootfile in which histogram contains")
  parser.add_argument("--outfile", type = str, help="name of the outputfile, don't use .root at the end; because we will create up/down.root")
  #parser.add_argument("--histname", type = str, help="name of the histogram")
  parser.add_argument("--norm", type = float, help="normalization")
  args = parser.parse_args()

  histogram_list = ["hist_reco_ph_pt_full_weighted", "hist_reco_ph_eta_full_weighted", "hist_reco_ph_drphl1_full_weighted", "hist_reco_drphb_full_weighted", "hist_reco_drlj_full_weighted", "hist_reco_j1_pt_full_weighted"]
  #histogram_list = ["hist_reco_ph_pt_full_weighted"]
  #obj = AddNormalization(args.rootfile, args.histname)
  obj = AddNormalization(args.rootfile, histogram_list)
  obj.set_norm_value(args.norm)
  obj.set_output_file_prefix(args.outfile)
  obj.save_in_rootfile()
