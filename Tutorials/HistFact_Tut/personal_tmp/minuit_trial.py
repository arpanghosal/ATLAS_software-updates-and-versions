import numpy as np
from iminuit import Minuit

# Define a Gaussian likelihood function
def log_likelihood(mu, sigma, data):
    return -0.5 * np.sum(np.log(2 * np.pi * sigma**2) + ((data - mu)**2) / sigma**2)

# Generate some data
data = np.random.normal(loc=1.0, scale=2.0, size=100)

# Define the initial parameter values and step sizes
init_vals = {'mu': 0.0, 'sigma': 1.0}
step_sizes = {'mu': 0.1, 'sigma': 0.1}

# Create an instance of the Minuit object
m = Minuit(log_likelihood, **init_vals)

# Set the step sizes
m.errors = step_sizes

# Set the limits on the parameters
m.limits = {'mu': (-10.0, 10.0), 'sigma': (0.1, 10.0)}

# Minimize the likelihood function and print the results
m.migrad()
print(m.values)

