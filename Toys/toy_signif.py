import pyhf
import json
import numpy as np
from tqdm import tqdm
from multiprocessing import Pool
import pickle
import os

def run_toys(workspace_path, n_toys, seed):
    with open(workspace_path, 'r') as workspace_file:
        workspace_spec = json.load(workspace_file)

    workspace = pyhf.Workspace(workspace_spec)
    model = workspace.model()

    test_statistics = np.zeros(n_toys)
    init_pars = model.config.suggested_init()
    par_bounds = model.config.suggested_bounds()
    fixed_params = model.config.suggested_fixed()
    bkg_pars = pyhf.infer.mle.fixed_poi_fit(
        0.0,
        model.expected_data(init_pars),
        model,
        init_pars,
        par_bounds,
        fixed_params,
    )
    bkg_pdf = model.make_pdf(bkg_pars)
    
    np.random.seed(seed)
    for i in range(n_toys):
        try:
            toy_data = bkg_pdf.sample()
            test_statistics[i] = pyhf.infer.test_statistics.q0(0, toy_data, model, init_pars, par_bounds, fixed_params)
        except:
            test_statistics[i] = -1

        if i % 500 == 0:
            print(f"Processed {i} toys starting with seed {seed}")

    return test_statistics


if __name__ == '__main__':
    pyhf.set_backend("jax")
    
    ntoys = 50000 # per process (core)
    seed = 77777 + int(os.getenv('SLURM_ARRAY_TASK_ID'))
    print("Random seed:", seed)
    
    def wrapper(i):
        return run_toys('unblinded_phconvBinned.json', ntoys, seed*ntoys+i)

    with Pool(60) as p:
        results = p.map(wrapper, range(60))
    
    result = np.concatenate(results)
    
    job_name = os.getenv('SLURM_JOB_ID') + '_' + os.getenv('SLURM_ARRAY_TASK_ID')
    with open(F'/work/ws-tmp/g051663-toys_Trial2/Toys_KFactor1p7_ttyyUnblinded_Trial4_correctedBDT/more_jobs/test_stats_{job_name}.pkl', 'wb') as f:
        pickle.dump(result, f)
    
    print(f"Pickle file test_stats_{job_name}.pkl created with {len(result)} toys")
