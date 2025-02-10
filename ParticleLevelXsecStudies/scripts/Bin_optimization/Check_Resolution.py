#!/usr/bin/env python3

"""
This class is to check the resolution of an observable (unfolding variable).
Resolution for varable pT = (pT_reco - pT_truth)
For a certain bin width (starting with fine binning), Lets say we have a bin [30 - 35]. 
what is the mean of the resolution  in that bin ( ideally should be zero) and also
calcualte the sigma of the resolution for that bin. That will be the error of that bin
which will give the error/uncertainty/resolution of that bin.



"""

class Check_Resolution:

  def __init__(self) -> None:
