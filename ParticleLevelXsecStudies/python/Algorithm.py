import imp
from ROOT import Algorithm as AlgorithmCpp
from ROOT import TFile

from log import *


class Algorithm(object):
  """ Wrapper around the c++ Algorithm class
 """

  def __init__(self, name):
    log_s(3,"INFO", "entering Algorithm::__init__")
    self.name = name

    self.alg = AlgorithmCpp()
    log_s(3,"INFO", "exiting Algorithm::__init__")

  def setSumw2(self):
    log_s(3,"INFO", "entering Algorithm::setSumw2()")
    """ Calls Sumw2 for all the histograms
  """
    for attrName in dir(self.alg):
      attr = getattr(self.alg, attrName)
      if hasattr(attr, "Sumw2"):
        attr.Sumw2()
    log_s(3,"INFO", "exiging Algorithm::setSumw2()")

  def save(self, prefix):
    log_s(3,"INFO", "entering Algorithm::save()")
    """ Saves the histograms into the output file.
  """
    # save everything into the ROOT file.
    #f = TFile.Open("histograms.{}.{}.root".format(prefix, self.name), "recreate")
    #f.cd()

    # printout
    #print "Histograms saved into file: {}".format(f.GetName())

    # Loop throught all attributes of self.alg class
    # and save all classes that have "Write" method
    for attrName in dir(self.alg):
      attr = getattr(self.alg, attrName)
      if hasattr(attr, "Write"):
        attr.Write()
    log_s(3,"INFO", "exiting Algorithm::save()")

    # close the file
    #f.Close()

  def save_rejecting_pattern(self, prefix, pattern):
    """ Saves the histograms into the output file.
  """
    # save everything into the ROOT file.
    #f = TFile.Open("histograms.{}.{}.root".format(prefix, self.name), "recreate")
    #f.cd()

    # printout
    #print "Histograms saved into file: {}".format(f.GetName())

    # Loop throught all attributes of self.alg class
    # and save all classes that have "Write" method
    for attrName in dir(self.alg):
      attr = getattr(self.alg, attrName)
      if pattern in attrName: continue
      if hasattr(attr, "Write"):
        attr.Write()

    # close the file
    #f.Close()
