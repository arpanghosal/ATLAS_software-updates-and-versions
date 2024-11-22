21.11.2024
Here's what i was trying to do here. 
The /eos path these bastards had given didn't have all the files. So better to seelct only from what they upload on the webpage -> by project or by datatype.
Anyway, i was copying that whole txt file, pasting it here, checking with different bash scripts which ones had the DSIDs of my interest (expecially signal samples TOPQ1), and then using anothe bash script to keep only these matching dsid patterned files, and deleting the non-matched dsids (basically the first bash script only looks for bunch of numbers and these numbers can be present in the trailing characters too, so even those lines get saved as matched, even if the dsid doesn't.

Anyway, HERE'S WHAT TO DO??
Save the list in A.txt files
Delete trailing characters from name. So 
mc16_13TeV.508780.MGH7EG_ttyy_nonallhad_LO.deriv.DAOD_TOPQ1.e8448_s3126_r10724_p4512_tid39487888_00 430 1366886556849 2024-11-21 17:46:34
should be 
mc16_13TeV.508780.MGH7EG_ttyy_nonallhad_LO.deriv.DAOD_TOPQ1.e8448_s3126_r10724_p4512_tid39487888_00

Once you are done, check for DSIDs using check_numbers.sh script maybe.
If any string gets matched but it is not there in DSID, you can try to look for them and delete them. 
Then send using: 
$  rucio add-lifetime-exception --inputfile INPUTFILE --reason REASON --expiration EXPIRATIONSave the list in A.txt files

================================================================================================================================================================================


20.11.2024

Well i had to check the samples up for obsoletion, didn't i?
got the event*.txt*.gz file from the eos path, gunzip'ed it, everything.txt is big. 
Then used the bash script check_numbers.sh to scoop out the list of matching DSIDs and stored the matching ones in matched_lines.txt.
Most were tids, and < $ grep -v tid matched_lines.txt > helped to get non_tid-matched_linex.txt
