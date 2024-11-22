21.11.2024

Make sure to not have trailing characters in your datasets line, like timings and dater after tid_00 whatever.

I used the following command:
rucio add-lifetime-exception --inputfile trimmed_ttyy_Datasets.txt --reason "Datasets being used in Run2 ttgammagamma analysis group ANA-TOPQ-2023-03" --expiration 2025-12-01

Then the rucio1.log was created. ç
