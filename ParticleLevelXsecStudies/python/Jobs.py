#!/usr/bin/env python
import sys 
sys.path.append('')


from time import sleep
import subprocess
import os
from subprocess import call
# Adds the current directory to the Python path; adding run directory
import sys
sys.path.append(os.getcwd())
from config import *
"""
configurations

"""
# which control region
CR_tty_prod =  Job["CR_tty_prod"]
CR_tty_dec =  Job["CR_tty_dec"]
CR_fakes =  Job["CR_fakes"]
CR_gamma =  Job["CR_gamma"]
# name of the run directory
run_dir = Run_dir
# submit dry
dry = Job["dry"]

#submit only tty_prod or others
submit_tty_prod = Job["submit_tty_prod"]
submit_others = Job["submit_others"]

# build_path
shared_lib = runMe["cpp_lib"]
#path to the repo
#path_to_repo = General["path_to_repo"]

class Jobs(object):
  """ Execute event loops in parallel processes
  """
  # which jobs are configured. we have a hack near line 97
  configure_sample_muR_muF_pdf = False
  configure_submit_job_nom_exp_syst = False
  configure_submit_job_model_syst = False
  configure_submit_job_muR_muF_syst = False

  def __init__(self, eventLoops, uncertainty_name, path):
    """ Constructor. Generates parallel jobs for the provided eventloops
    """
    self.jobNames = []

    #output path where you want to save the outputs
    print(">>>> setting output path: {} ".format(path))
    self.output_path=path
    ## treename
    self.treename = ""
    ## set which obj systematic to use for event weight
    self.use_event_weight= "" 
    self.use_event_weight_index= 9999
    ## uncertainty name
    self.uncertainty_name_attr = uncertainty_name

    """ whether to run with particle and nominal loop together or them separately
    """
    self.isParticleNominalLoop = False
    ## eventloop obj
    self.eventLoops_attr = eventLoops
    #for eventLoop in eventLoops:
    #  self.createExecutable(eventLoop, uncertainty_name)

    #

  def set_tree_name(self, tree):
    self.treename = tree
    print("setting tree name: {}".format(self.treename))

  def setFlag_isParticleNominalLoop(self):
    self.isParticleNominalLoop = True

  ## set flag here so that which event weight to use
  def set_use_event_weight(self, weight_branch_name):
    self.use_event_weight= weight_branch_name
    print("setting branch for event weight: {}".format(self.use_event_weight))

  def set_use_event_weight_index(self, weight_branch_name,index):
    self.use_event_weight= weight_branch_name
    self.use_event_weight_index= index
    print("setting branch for event weight: {}".format(self.use_event_weight))



  ## create executable; previously it was in the initialization
  def create_executable(self):
    for eventLoop in self.eventLoops_attr:
      self.createExecutable(eventLoop, self.uncertainty_name_attr)

  def createExecutable(self, eventLoop, uncertainty_name):
    """ for a given event loop, generate stand-alone python script
    """
    #jobName = "job.{}.{}.py".format(eventLoop.name, uncertainty_name)
    jobName = "job.{}.{}.{}.py".format(eventLoop.name, uncertainty_name,self.use_event_weight_index)
    ''' setting the flag
    '''
    self.setFlag_isParticleNominalLoop()  ## calling this here just to set the values
    #self.use_event_weight() ## calling this here just to set the values
    # open py file for writing
    with open(jobName, "w") as f:
      # create common steering script preamble
      f.write('#!/usr/bin/env python\n')
      f.write('import sys\n')
      f.write("sys.path.append('{}/python')\n".format(os.getenv('NTUPLE_ANALYSIS_BASE_DIR')))
      f.write('from ROOT import gSystem, TH1\n')
      f.write('TH1.AddDirectory(False)\n')
      f.write('gSystem.Load("{}")\n'.format(shared_lib))
      f.write('from Samples import *\n')
      f.write('from Algorithms import * \n')

      # create EventLoop class; #FIXME
      className = eventLoop.__class__.__name__
      #index = eventLoop.index
      if not (Jobs.configure_sample_muR_muF_pdf):
        f.write('eventLoop = {0}()\n'.format(className))
      else:
        sampleName= eventLoop.name
        index = eventLoop.index
        f.write('eventLoop = {0}("{1}",{2})\n'.format(className, sampleName, index))

      # create algorithm classes
      f.write('algs = []\n')
      for alg in eventLoop.algs:
        algClassName = alg.__class__.__name__
        f.write('algs += [ {}() ]\n'.format(algClassName))
      f.write('eventLoop.addAlgorithms( algs )\n')

      # execute and save calls
      #if(self.isParticleNominalLoop): f.write('eventLoop.execute_nominal_particle()\n')
      #else: f.write('eventLoop.execute()\n')
      #f.write('eventLoop.setTreeName(\"{}\")\n'.format(uncertainty_name))
      print("printing the tree name {}".format(self.treename))
      f.write('eventLoop.setTreeName(\"{}\")\n'.format(self.treename))
      if(self.use_event_weight_index != 9999):
        f.write('eventLoop.set_eventweight_with_objsyst_index(\"{}\",{})\n'.format(self.use_event_weight, self.use_event_weight_index ))
      else:
        f.write('eventLoop.set_eventweight_with_objsyst(\"{}\")\n'.format(self.use_event_weight))
      if(CR_tty_prod): f.write("eventLoop.use_CR_tty_prod() \n")
      if(CR_tty_dec): f.write("eventLoop.use_CR_tty_dec() \n")
      if(CR_fakes): f.write("eventLoop.use_CR_fakes() \n")
      if(CR_gamma): f.write("eventLoop.use_CR_gamma() \n")
      f.write('eventLoop.execute()\n')
      f.write('eventLoop.save(\"{}_{}\", \"{}\")\n'.format(uncertainty_name, self.use_event_weight_index, self.output_path))
      '''
      execute particle level only for signal samples
      also calculate migration matrix only when the flag set_execute_particle is on
      '''
      f.write('if(eventLoop.get_execute_particle()):\n')
      f.write('  eventLoop.setTreeName(\"particleLevel\")\n')
      f.write('  eventLoop.set_update_rootfile(\"True\")\n')
      if(self.use_event_weight_index != 9999):
        f.write('  eventLoop.set_eventweight_with_objsyst_index(\"{}\",{})\n'.format(self.use_event_weight, self.use_event_weight_index ))
      else:
        f.write('  eventLoop.set_eventweight_with_objsyst(\"{}\")\n'.format(self.use_event_weight))
      if(CR_tty_prod): f.write("  eventLoop.use_CR_tty_prod() \n")
      if(CR_tty_dec): f.write("  eventLoop.use_CR_tty_dec() \n")
      if(CR_fakes): f.write("  eventLoop.use_CR_fakes() \n")
      if(CR_gamma): f.write("  eventLoop.use_CR_gamma() \n")
      f.write('  eventLoop.execute()\n')
      #f.write('  eventLoop.save(\"{}\")\n'.format(uncertainty_name))
      f.write('  eventLoop.save(\"{}_{}\", \"{}\")\n'.format(uncertainty_name, self.use_event_weight_index, self.output_path))
      f.write('if(eventLoop.get_execute_particle()):\n')
      f.write('  eventLoop.set_update_rootfile(\"True\")\n')
      f.write('  eventLoop.set_is_reco_nominal_matched_loop(\"True\")\n')
      if(self.use_event_weight_index != 9999):
        f.write('  eventLoop.set_eventweight_with_objsyst_index(\"{}\",{})\n'.format(self.use_event_weight, self.use_event_weight_index ))
      else:
        f.write('  eventLoop.set_eventweight_with_objsyst(\"{}\")\n'.format(self.use_event_weight))
      if(CR_tty_prod): f.write("  eventLoop.use_CR_tty_prod() \n")
      if(CR_tty_dec): f.write("  eventLoop.use_CR_tty_dec() \n")
      if(CR_fakes): f.write("  eventLoop.use_CR_fakes() \n")
      if(CR_gamma): f.write("  eventLoop.use_CR_gamma() \n")
      f.write('  eventLoop.execute_nominal_particle()\n')
      #f.write('  eventLoop.save(\"{}\")\n'.format(uncertainty_name))
      f.write('  eventLoop.save(\"{}_{}\", \"{}\")\n'.format(uncertainty_name, self.use_event_weight_index, self.output_path))
      f.write('print ("all OK")\n')

      # save the job file name for further use
      print ("Generated job executable {}".format(jobName))
      """ only add those jobs which i want to run; sometimes I only want to 
          run over ttgamma_prod jobs and sometimes I want to run other jobs just 
          like this option is there for condor submit case
      """
      if(not submit_tty_prod and submit_others): 
        if not (".ttgamma_prod." in jobName or ".tty_prod_" in jobName or ".ttgamma_dec." in jobName or ".tty_dec_" in jobName):
          self.jobNames += [ jobName ]
      if (not submit_others and submit_tty_prod):
        if ".ttgamma_prod." in jobName or ".ttgamma_dec." in jobName or ".tty_prod_" in jobName or ".tty_dec_" in jobName:
          self.jobNames += [ jobName ]


  def execute(self, nProcesses=50, niceness=-10):
    """ Executes parallel jobs
        nProcesses - max number of parallel processes
        niceness - how nice we are to other users of the computer.
    """
    jobsToSubmit = self.jobNames[:] # copy the list of jobs
    runningProcesses = []
    msg = ""
    if dry: return 
    while True:
      # printout
      newMsg = "{} jobs out of {} running...".format(len(runningProcesses), len(self.jobNames))
      if newMsg!=msg:
        print (newMsg)
        msg = newMsg

      # execute new job. Will only happen if number of running jobs is less than nProcesses
      if len(jobsToSubmit) > 0 and len(runningProcesses) < nProcesses:
        command = "python \"{}\" > tmp/{}.log 2>&1".format(jobsToSubmit[0], jobsToSubmit[0])
        print ("Submitting job '{}'".format(jobsToSubmit[0]))
        proc = subprocess.Popen("nice -n {} {}".format(niceness,command), shell=True)
        runningProcesses += [ proc ]
        jobsToSubmit.remove(jobsToSubmit[0])

      # check how many jobs running
      for proc in runningProcesses[:]:
        if proc.poll() != None:
          # this process has terminated. Remove from the running
          runningProcesses.remove(proc)

      # exit the loop if all is submitted/done
      if len(jobsToSubmit)+len(runningProcesses)==0:
        print ("Done")
        break

      # Wait if not in the submission stage
      if len(jobsToSubmit)==0 or len(runningProcesses) >= nProcesses:
        sleep(1)


  def execute_in_condor(self, nProcesses=8, niceness=10):
    if(Jobs.configure_submit_job_nom_exp_syst):
      """
      submit ttgamma_prod jobs separately (single) because it takes lot of time; because of particle level info
      write all other jobs in a single .sh file and submit together. meaning other 34 (out of 35) jobs will be submitted together
      """
      jobsToSubmit = self.jobNames[:] # copy the list of jobs
      ## make the name from  job.zjets.nominal.py job.nominal.py+.sh
      job_name = jobsToSubmit[0]
      splitted_job_name = job_name.split('.')
      job = "{}.{}.{}".format(splitted_job_name[0] ,splitted_job_name[2] ,splitted_job_name[3]) #job.nominal.py
      # create executable
      executable_tty_prod = job + ".tty_prod"+".{}.sh".format(self.use_event_weight_index)
      executable_others = job + ".others"+".{}.sh".format(self.use_event_weight_index)
      f = open(executable_others, "w")
      f.write("#!/usr/bin/env bash \n")
      f.write("source {}/setup.sh \n".format(os.getenv('NTUPLE_ANALYSIS_BASE_DIR')))
      f.write("cd $NTUPLE_ANALYSIS_BASE_DIR \n")
      f.write("cd ./build \n ")
      f.write("source ../setup.sh \n")
      f.write("cd ../{}\n".format(run_dir))
      for job in jobsToSubmit:
        if "job.ttgamma_prod" in job or "job.ttgamma_dec" in job: continue
        f.write("python {} > tmp/{}.log 2>&1 \n".format(job, job))
      f.write("cd .. \n")
      f.close()
      # write ttgamma_prod .sh file
      f = open(executable_tty_prod, "w")
      f.write("#!/usr/bin/env bash \n")
      f.write("source {}/setup.sh \n".format(os.getenv('NTUPLE_ANALYSIS_BASE_DIR')))
      f.write("cd $NTUPLE_ANALYSIS_BASE_DIR \n")
      f.write("cd ./build \n ")
      f.write("source ../setup.sh \n")
      f.write("cd ../{}\n".format(run_dir))
      for job in jobsToSubmit:
        if "job.ttgamma_prod" in job or "job.ttgamma_dec" in job:
          f.write("python {} > tmp/{}.log 2>&1 \n".format(job, job))
      f.write("cd .. \n")
      f.close()

      condor_file_name_others = job+".others"+".{}.sub".format(self.use_event_weight_index)
      condorfile=open(condor_file_name_others, "w")
      condorfile.write("executable = {}\n".format(executable_others))
      #condorfile.write("log = {}.log\n".format(condor_file_name))
      #condorfile.write("error = {}.txt\n".format(condor_file_name))
      condorfile.write("should_transfer_files = Yes\n")
      condorfile.write("when_to_transfer_output = ON_EXIT\n")
      #condorfile.write("+MaxRuntime =  espresso \n")
      condorfile.write("+MaxRuntime =  3600 \n")
      condorfile.write("queue\n")
      condorfile.close()

      condor_file_name_tty_prod = job+".{}.sub".format(self.use_event_weight_index)
      condorfile=open(condor_file_name_tty_prod, "w")
      condorfile.write("executable = {}\n".format(executable_tty_prod))
      #condorfile.write("log = {}.log\n".format(condor_file_name))
      #condorfile.write("error = {}.txt\n".format(condor_file_name))
      condorfile.write("should_transfer_files = Yes\n")
      condorfile.write("when_to_transfer_output = ON_EXIT\n")
      #condorfile.write("+MaxRuntime =  espresso \n")
      condorfile.write("+MaxRuntime =  5400\n")
      condorfile.write("queue\n")
      condorfile.close()


      call("chmod +x {}".format(executable_others), shell=True)
      call("chmod +x {}".format(executable_tty_prod), shell=True)
      condor_sub_cmd_others = "condor_submit" + " " + condor_file_name_others
      condor_sub_cmd_tty_prod = "condor_submit" + " " + condor_file_name_tty_prod
      if(submit_others): print (">>>  submitting job for {0}   <<<".format(condor_sub_cmd_others))
      if(submit_tty_prod): print (">>>  submitting job for {0}   <<<".format(condor_sub_cmd_tty_prod))
      if not dry: 
        if (submit_others):
          call(condor_sub_cmd_others, shell=True)
        if (submit_tty_prod):
          call(condor_sub_cmd_tty_prod, shell=True)

    if (Jobs.configure_submit_job_model_syst or Jobs.configure_submit_job_muR_muF_syst):
      """
      submit ttgamma_prod jobs separately (single) because it takes lot of time; because of particle level info
      write all other jobs in a single .sh file and submit together. meaning other 34 (out of 35) jobs will be submitted together
      """
      jobsToSubmit = self.jobNames[:] # copy the list of jobs
      ## make the name from  job.zjets.nominal.py job.nominal.py+.sh
      job_name = jobsToSubmit[0]
      splitted_job_name = job_name.split('.')
      job = "{}.{}.{}".format(splitted_job_name[0] ,splitted_job_name[2] ,splitted_job_name[3]) #job.nominal.py
      # create executable
      executable_others = job + ".others"+".{}.sh".format(self.use_event_weight_index)
      tty_job_list = []
      f = open(executable_others, "w")
      f.write("#!/usr/bin/env bash \n")
      f.write("source {}/setup.sh \n".format(os.getenv('NTUPLE_ANALYSIS_BASE_DIR')))
      f.write("cd $NTUPLE_ANALYSIS_BASE_DIR \n")
      f.write("cd ./build \n ")
      f.write("source ../setup.sh \n")
      f.write("cd ../{}\n".format(run_dir))
      for job in jobsToSubmit:
        if "job.ttyy_prod" in job or "job.tty_dec" in job: 
          tty_job_list.append(job) 
          continue
        f.write("python {} > tmp/{}.log 2>&1 \n".format(job, job))
      f.write("cd .. \n")
      f.close()

      condor_file_name_others = job+".others"+".{}.sub".format(self.use_event_weight_index)
      condorfile=open(condor_file_name_others, "w")
      condorfile.write("executable = {}\n".format(executable_others))
      #condorfile.write("log = {}.log\n".format(condor_file_name))
      #condorfile.write("error = {}.txt\n".format(condor_file_name))
      condorfile.write("should_transfer_files = Yes\n")
      condorfile.write("when_to_transfer_output = ON_EXIT\n")
      #condorfile.write("+MaxRuntime =  espresso \n")
      condorfile.write("+MaxRuntime =  3600 \n")
      condorfile.write("queue\n")
      condorfile.close()

      call("chmod +x {}".format(executable_others), shell=True)
      condor_sub_cmd_others = "condor_submit" + " " + condor_file_name_others
      if(submit_others): print (">>>  submitting job for {0}   <<<".format(condor_sub_cmd_others))
      #uncomment this
      if not dry: 
        if (submit_others):
          call(condor_sub_cmd_others, shell=True)


      # deal tty_prod jobs separately.this takes time. submit one by one. 
      for job in tty_job_list:
        # write ttgamma_prod .sh file
        executable_tty_prod = job + ".tty_prod"+".{}.sh".format(self.use_event_weight_index)
        f = open(executable_tty_prod, "w")
        f.write("#!/usr/bin/env bash \n")
        f.write("source {}/setup.sh \n".format(os.getenv('NTUPLE_ANALYSIS_BASE_DIR')))
        f.write("cd $NTUPLE_ANALYSIS_BASE_DIR \n")
        f.write("cd ./build \n ")
        f.write("source ../setup.sh \n")
        f.write("cd ../{}\n".format(run_dir))
        num_scripts = 0
        if "job.tty_prod" in job or "job.tty_dec" in job:
          num_scripts += 1
          f.write("python {} > tmp/{}.log 2>&1 \n".format(job, job))
        f.write("cd .. \n")
        f.close()

        condor_file_name_tty_prod = job+".{}.sub".format(self.use_event_weight_index)
        condorfile=open(condor_file_name_tty_prod, "w")
        condorfile.write("executable = {}\n".format(executable_tty_prod))
        #condorfile.write("log = {}.log\n".format(condor_file_name))
        #condorfile.write("error = {}.txt\n".format(condor_file_name))
        condorfile.write("should_transfer_files = Yes\n")
        condorfile.write("when_to_transfer_output = ON_EXIT\n")
        #condorfile.write("+MaxRuntime =  espresso \n")
        condorfile.write("+MaxRuntime =  5400 \n")
        condorfile.write("queue\n")
        condorfile.close()

        call("chmod +x {}".format(executable_tty_prod), shell=True)
        condor_sub_cmd_tty_prod = "condor_submit" + " " + condor_file_name_tty_prod
        if (submit_tty_prod): print (">>>  submitting job for {0}   <<<".format(condor_sub_cmd_tty_prod))
        if not dry: 
          if num_scripts == 0: continue
          if(submit_tty_prod):
            call(condor_sub_cmd_tty_prod, shell=True)




