#path_to_file1="/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_prod/"
#path_to_file2="/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_dec/PL"
#
## merge tty_dec nominal samples
#python merge_particle_level.py --file1 $path_to_file1/mc16a_TOPQ1_ttgamma_LO_dec500800.1.root --file2 $path_to_file2/mc16a_TOPQ1_ttgamma_LO_dec500800.1.root
#python merge_particle_level.py --file1 $path_to_file1/mc16d_TOPQ1_ttgamma_LO_dec500800.1.root --file2 $path_to_file2/mc16d_TOPQ1_ttgamma_LO_dec500800.1.root
#python merge_particle_level.py --file1 $path_to_file1/mc16e_TOPQ1_ttgamma_LO_dec500800.1.root --file2 $path_to_file2/mc16e_TOPQ1_ttgamma_LO_dec500800.1.root

#path_to_file1="/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_prod/"
#path_to_file2="/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_dec/PL"
#
#
## merge tty_dec Herwig7 samples
#python merge_particle_level.py --file1 $path_to_file1/mc16a_TOPQ1_ttgamma_NLO_prod_H7504553.1.root --file2 $path_to_file2/mc16a_TOPQ1_ttgamma_NLO_prod_H7504553.1.root
#python merge_particle_level.py --file1 $path_to_file1/mc16d_TOPQ1_ttgamma_NLO_prod_H7504553.1.root --file2 $path_to_file2/mc16d_TOPQ1_ttgamma_NLO_prod_H7504553.1.root
#python merge_particle_level.py --file1 $path_to_file1/mc16e_TOPQ1_ttgamma_NLO_prod_H7504553.1.root --file2 $path_to_file2/mc16e_TOPQ1_ttgamma_NLO_prod_H7504553.1.root

path_to_file1="/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_prod/"
path_to_file2="/eos/home-b/bmondal/physics_analysis/tty/ljet/mini-ntuple/v12/v1/ttgamma_dec/PL"
# merge tty_dec Herwig7 samples
python merge_particle_level.py --file1 $path_to_file1/mc16a_TOPQ1_ttgamma_LO_dec_H7504689.1.root --file2 $path_to_file2/mc16a_TOPQ1_ttgamma_LO_dec_H7504689.1.root
python merge_particle_level.py --file1 $path_to_file1/mc16d_TOPQ1_ttgamma_LO_dec_H7504689.1.root --file2 $path_to_file2/mc16d_TOPQ1_ttgamma_LO_dec_H7504689.1.root
python merge_particle_level.py --file1 $path_to_file1/mc16e_TOPQ1_ttgamma_LO_dec_H7504689.1.root --file2 $path_to_file2/mc16e_TOPQ1_ttgamma_LO_dec_H7504689.1.root
