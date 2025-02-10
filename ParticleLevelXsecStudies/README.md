This project is created for analyzing the ntuple.

**Descriptions:**

- Data class contains the structure of the Tree 

- EventLoop class handles the looping over each event 

- Algorithm - Here we write the code for calculating different things

- Cut class helps to use selections without hardcoding it inside the algorithm

- Algorithm.py, EventLoop.py are python wrappers around the c++ class.

- Samples.py contains the information about the samples

- runMe.py this is the main executable.

**Steps:**
The best directory sturcture should be like this:
`build`, `run`, `source`.

```bash
$ mkdir build run
$ git clone
$ mv Ntuple_Analysis source  # renaming the cloned repo to "source"
```

1. **Compiling**

```bash
cd build
source ../source/setup.sh
cmake ../source/
make
```


2. **Running:** from the `run` directory `python ../source/runMe.py` will run over the input samples and create output root file containing
histograms objects with information of z position of primary vertex and of photon. 
Input samples path can be chaged in the Samples.py
3. **Plotting:** `python ../source/PlotMe.py` can be used to make control plots and other plots with the output root files.


**some more description about how this framework works:**
* Data.h : this is the tree structure of the nominal tree
* ParticleLevelTree.h: this is the tree structure of the particle level tree
* EventLoop is the class which handles all the initialization and execution of the algorithm

***IMPORTANT***
* If you want to run over differnet tree for example over particle and nominal tree then you should cerate two eventloop
* If you want to run over one tree then one event loop is enough


Steps:
  - make Run directory "mkdir run"
  - create a config file "config.py"
  - submit job from run dir: python ../python/runMe.py
  - When jobs completed. check and resubmit mising jobs: 
   ``` python ../scripts/submit_missing_jobs.py --path ~/eos/physics_analysis/tty/ljet/Unfolding_samples/v12/Unfolding_inputs_v12_v5/output_folder/ --bash-filename submit_corrupted_files.sh --run-dir "run" --submit True ```
  - It could happen that some of the files are impure. Run FindImpureFiles.py (this is stored in script folder) from run folder.   

