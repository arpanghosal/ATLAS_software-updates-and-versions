#!/bin/bash
shopt -s expand_aliases
export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
alias setupATLAS='source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh'

# Determine where this script is located (this is surprisingly difficult).
if [ "${BASH_SOURCE[0]}" != "" ]; then
    # This should work in bash.
    _src=${BASH_SOURCE[0]}
elif [ "${ZSH_NAME}" != "" ]; then
    # And this in zsh.
    _src=${(%):-%x}
elif [ "${1}" != "" ]; then
    # If none of the above works, we take it from the command line.
    _src="${1/setup.sh/}/setup.sh"
else
    echo -e "SETUP\t Failed to determine the TTGamma base directory. Aborting ..."
    echo -e "SETUP\t Can you give the source script location as additional argument? E.g. with"
    echo -e "SETUP\t . ../foo/bar/scripts/setup.sh ../foo/bar/scripts"
    return 1
fi



#setupATLAS 
#lsetup cmake
#lsetup "root 6.20.06-x86_64-centos7-gcc8-opt"

module load cmake
module load cern/root
## this dir
export NTUPLE_ANALYSIS_BASE_DIR="$(cd -P "$(dirname "${_src}")" && pwd)"
export RUN_DIR=${PWD}
#cmake ${NTUPLE_ANALYSIS_BASE_DIR} 

echo ">>> exporting binaries and scripts <<<" 
thisDir=$(dirname $(readlink -f ${BASH_SOURCE[0]}))
export PATH=$PATH:$thisDir/build/:$thisDir:
export PATH=$PATH:$thisDir/python/:$thisDir:
export PATH=$PATH:$thisDir/scripts/:$thisDir:
echo $thisDir

