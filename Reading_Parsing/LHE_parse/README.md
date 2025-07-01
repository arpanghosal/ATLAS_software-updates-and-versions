Paths from which ttyy 2->8 LHE files were taken:

/afs/cern.ch/user/a/aghosal/eos/ttyy_samples/event_production/full_xptl_10_ptl_4/2_pythia_50K
/afs/cern.ch/user/a/aghosal/eos/ttyy_samples/event_production/full_xptl_10_ptl_4/2_herwig_50K
/afs/cern.ch/user/a/aghosal/eos/ttyy_samples/event_production/full_xptl_10_ptl_4/pythia



They were untarred to get the \*.events  ASCII file.
$ ar -xzf tmp_LHE_events

Then the python codes were used to count the contribution from ggF and qq'
$ python3 parse_lhe_qq.py -> spits out gg and qq' contris
$ python3 parse_lhe.py    -> spits out only gg contris


For ttyy, it was seen that from the MCs, we get ~70% events from ggF, ~30% from qq'.
Following, for example:
"""
Total events found in file: 11000
Number of gluon-gluon (gg) initiated events: 7872
Number of quark-quark/antiquark (qq/qqbar) initiated events: 3128
Number of quark-gluon (qg) initiated events: 0
Number of other/unclassified events: 0
"""


And for 55K events files, ~38800 from gg, ~16200 from qq'.

