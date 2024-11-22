21.11.2024

total 3.0M
drwxr-xr-x. 2 aghosal zp 2.0K Nov 22 03:35 .
drwxr-xr-x. 5 aghosal zp 2.0K Nov 22 03:35 ..
-rw-r--r--. 1 aghosal zp 3.1K Nov 21 20:00 hits_matchingdsids.txt
-rw-r--r--. 1 aghosal zp 2.9M Nov 21 19:30 HITS.txt
-rwxr-xr-x. 1 aghosal zp 1.6K Nov 22 03:35 check_numbers.sh
-rwxr-xr-x. 1 aghosal zp  555 Nov 22 03:35 delete_unmatched_HITS.sh
-rw-r--r--. 1 aghosal zp  62K Nov 21 20:14 matched_lines_HITS.txt
-rwxr-xr-x. 1 aghosal zp 1.8K Nov 22 03:35 nonDSID.sh
-rw-r--r--. 1 aghosal zp  864 Nov 21 20:08 non_matching_HITS_numbers.txt
-rw-r--r--. 1 aghosal zp    0 Nov 22 03:35 README.md
-rwxr-xr-x. 1 aghosal zp  326 Nov 22 03:35 sort_unique.sh
-rw-r--r--. 1 aghosal zp  336 Nov 21 20:02 unique_HITS_numbers.txt



As you can see, with DAODs it was rather simpler, it only havd few DAOD_TOPQ1 files.

But with hits file and hits file it got trickier. What i did was:
1. first copy the file into HITS.txt.
2. Run the check_numbers.sh bash script over it to check for matching list of DSIDs, saving them into a new file called matched_lines_HITS.txt.
3. But then this script also looks for numbers in the whole line, so if DSID pattern appears a the tail of a line, around or after *tid*, perhaps in time etc., it will also be saved. One has to remove them. So you need to save them somewhere i.e. first copy them to say hits_matchingdsids.txt
4. Once you have the dsids from the lines of matched_lines_HITS.txt, which itself derives from the main file, you just need to check which dsid is actually there and which not. 
5. So you can store these DSIDs from the matched lines file (matched_lines_HITS.txt.) to another file called 'hits_matchingdsids.txt'.
6. Then run again nonDSID.sh on this list to really see which DSIDs are there, and save the others (dsids' not needed and to be deleted) into non_matching_HITS_numbers.txt file. 
7. Add 'mc16_13TeV.' infront of all strings that don't get matched in the non_matching_HITS_numbers.txt file and now you have all the files that are there in matched_lines_HITS.txt which don't need to be there. 
8. Oh also, at this point you can also run the sort_unique.sh script to sort and save/keep only 1 copy of reepeated dsids. 
9. Finally you can use delete_unmatched_HITS.sh to match the unmatched strings of dsid's from the matched_lines_HITS.txt file.

Now all these instructons may seem to you a bit ad-hoc and random; they are. I am half ass drunk and asleep during my night shift when i am jotting these down. Probably i should have done it in simpler way - just get the whole list, and first delete the trailing characters from each line using following lines:

----------------------------------------------------------------------------

"#!/bin/bash

# Input and output file paths
input_file="non_matching_HITS_numbers.txt"
output_file="tid_trimmed_HITS_numbers.txt"

# Use sed to remove trailing parts of lines after "tid*00"
sed 's/\(tid[0-9]\{8\}_00\).*/\1/' "$input_file" > "$output_file"

echo "Trailing characters after 'tid*00' have been removed and saved to $output_file."
"
----------------------------------------------------------------------------
This would have made files much simpler to handle as then there would be lesser chances of having string matches from these trailing characters after *tid_00 whatever.
Anyway, then you can use script to check for matching dsids (check_numbers.sh) etc. etc.

Now, as for sending, you store everything in a single file - all DAOD_TOPQ1, HITS, simul.HITS. - datasets per line, and then just run the rucio add-lifetime-exception command as in :
https://twiki.cern.ch/twiki/bin/viewauth/AtlasComputing/DDMLifetimeModel#Exception_Requests 
