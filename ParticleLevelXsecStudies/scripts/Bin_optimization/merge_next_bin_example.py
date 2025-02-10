#!/usr/bin/env python
from ROOT import TH1F

# Create a histogram with 10 bins
hist = TH1F("hist", "Histogram Title", 10, 0, 10)

hist.FillRandom("gaus",5000);

# Print the content of the first bin
print("Bin 1 content: {} \t error: {}".format(hist.GetBinContent(1), hist.GetBinError(1)))

# Print the content of the second bin
print("Bin 2 content: {} \t error: {}".format(hist.GetBinContent(2), hist.GetBinError(2)))

# Merge the content of the second bin into the first bin
hist.AddBinContent(1, hist.GetBinContent(2))

# Print the content of the first bin after merging
print("Bin 1 (merged) content: {} \t error: {}".format(hist.GetBinContent(1), hist.GetBinError(1)))

# Print the content of the second bin after merging
print("Bin 2 (merged) content: {} \t error: {}".format(hist.GetBinContent(2), hist.GetBinError(2)))