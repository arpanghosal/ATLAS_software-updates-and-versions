# module for logging

# Adds the current directory to the Python path; adding run directory
import sys
import sys 
sys.path.append('')

import os
sys.path.append(os.getcwd())
from config import *

LOG_LEVEL = Log["log"]
def log_s(level, debug, format):
    if(level <= LOG_LEVEL):
        print("[{0}]:  {1}".format(debug, format))
