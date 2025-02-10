#!/usr/bin/env bash
rm run_which_got_crashed.log
grep -l -ri "ReferenceError" job.*.*.py.log >> run_which_got_crashed.log
python run_which_got_crashed.py
