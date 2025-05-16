#!/bin/bash
#SBATCH --time=1-00:00:00
#SBATCH --partition=medium
#SBATCH --cpus-per-task=64
#SBATCH --array=1-500


#source /home/db466094/venv_python3.11/bin/activate
python3 toy_signif.py
