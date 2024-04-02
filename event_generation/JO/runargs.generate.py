# Run arguments file auto-generated on Thu Aug 24 08:01:08 2023 by:
# JobTransform: generate
# Version: $Id: trfExe.py 792052 2017-01-13 13:36:51Z mavogel $
# Import runArgs class
from PyJobTransforms.trfJobOptions import RunArguments
runArgs = RunArguments()
runArgs.trfSubstepName = 'generate' 

runArgs.randomSeed = 1234
runArgs.generatorJobNumber = 0
runArgs.printEvts = 5
runArgs.lheOnly = 0
runArgs.maxEvents = 10
runArgs.jobConfig = ['999999']
runArgs.generatorRunMode = 'run'
runArgs.firstEvent = 1
runArgs.cleanOut = 0
runArgs.ecmEnergy = 13000.0
runArgs.ignoreBlackList = False
runArgs.ignoreTestLHE = False
runArgs.VERBOSE = False

# Input data

# Output data
runArgs.outputEVNTFile = 'tty_yFromProd.EVNT.root'
runArgs.outputEVNTFileType = 'EVNT'

# Extra runargs

# Extra runtime runargs

# Literal runargs snippets
