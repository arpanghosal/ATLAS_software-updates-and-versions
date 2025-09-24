11.04.2025
----------


$ setupATLAS -c centos7
$ lsetup cmake
$ lsetup "views LCG_99 x86_64-centos7-gcc8-opt"
From inside build, do
$ cmake ../
$ make
Maybe cmake is not needed everytime, but everytime you make some changes in scripts, you need to make.


Go to util/example.cc -> make whatever changes you want to make there.
Then from inside build
$ make
$ ./bin/example       

The plot gets made in the build/ as example.png.

I made this change in Root/BlinderPlotter.cc
#157     gPad->SetLeftMargin(0.4); -> it was 0.2. That shifts the left margin, but probably you need to set the ATLAS internal label because right now it is also shifted. 


