import os

file=open("./run_which_got_crashed.log")
lines = file.readlines()
for line in lines:
  if 'data' in line: continue
  stripped_line = line[:-5] ## this will remove ".log" from each line
  run_bash_cmd = "python "+stripped_line+"  >> "+stripped_line+".log"
  print(run_bash_cmd)
  os.system('{}'.format(run_bash_cmd))
