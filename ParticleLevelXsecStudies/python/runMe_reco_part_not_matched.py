# here we load the shared library created using the Makefile
from ROOT import gSystem, TH1, TStopwatch
from ROOT import gSystem
gSystem.Load('../build/libAnalysis.so')
TH1.AddDirectory(False)

# now we can create instance of the class EventLoop
from Samples import *
eventLoops = []
#eventLoops += [ Sampletty() ]
eventLoops += [ SamplettyNominal() ]
eventLoops += [ SamplettyParticle() ]

# create algorithm
from Algorithms import *
for eventLoop in eventLoops:
  algs = []
  algs += [ Reco_particle_not_matched() ]
  # add the algorithm into the event loop
  eventLoop.addAlgorithms( algs )

# execute parallel jobs
timer = TStopwatch()
from Jobs import Jobs
jobs = Jobs(eventLoops)
jobs.execute()
timer.Stop()
print "The processing took {} s".format(timer.RealTime())
