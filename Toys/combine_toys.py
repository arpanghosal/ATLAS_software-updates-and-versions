import pyhf
import json
import numpy as np
import pickle
from glob import glob
from scipy.stats import norm

with open('unblinded_phconvBinned.json', 'r') as workspace_file:
    workspace_spec = json.load(workspace_file)

workspace = pyhf.Workspace(workspace_spec)

model = workspace.model()
# data = workspace.data(model)

init_pars = model.config.suggested_init()
par_bounds = model.config.suggested_bounds()
fixed_params = model.config.suggested_fixed()

obs_data = workspace.data(model)
obs_test_stat = pyhf.infer.test_statistics.q0(0, obs_data, model, init_pars, par_bounds, fixed_params)


asimov_data = model.expected_data(init_pars, include_auxdata=True) # np.array(data)
exp_test_stat = pyhf.infer.test_statistics.q0(0, asimov_data, model, init_pars, par_bounds, fixed_params)

all_test_stats = []
for result_file in glob('/work/ws-tmp/g051663-toys_Trial2/Toys_KFactor1p7_ttyyUnblinded_Trial4_correctedBDT/test_stats_*.pkl'):
        with open(result_file, 'rb') as f:
            test_stats = pickle.load(f)
            all_test_stats.append(test_stats)

all_test_stats = np.concatenate(all_test_stats)
all_test_stats = all_test_stats[all_test_stats >= 0]


exp_p_value = np.sum(all_test_stats >= exp_test_stat) / len(all_test_stats)
exp_significance = norm.ppf(1 - exp_p_value)


obs_p_value = np.sum(all_test_stats >= obs_test_stat) / len(all_test_stats)
obs_significance = norm.ppf(1 - obs_p_value)


print(f"Total number of toys: {len(all_test_stats)}")
print(f"Number of failed fits: {np.sum(all_test_stats < 0)}")
print(f"Expected test statistic: {exp_test_stat:.4f}")
print(f"Expected p-value: {exp_p_value}")
print(f"Expected significance: {exp_significance:.4f} sigma")
print(f"Observed test statistic: {obs_test_stat:.4f}")
print(f"Observed p-value: {obs_p_value}")
print(f"Observed significance: {obs_significance:.4f} sigma")
