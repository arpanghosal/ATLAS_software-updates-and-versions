
import uproot
import os

def check_bdt_output(file_path, output_file):
    with open(output_file, "a") as f:
        f.write(f"Checking {file_path}\n")
        with uproot.open(file_path) as root_file:
            for tree_name in root_file.keys():
                tree = root_file[tree_name]
                if "BDT_Output" in tree.keys():
                    f.write(f"  Tree '{tree_name}' in '{os.path.basename(file_path)}' has 'BDT_Output' variable.\n")
                else:
                    f.write(f"  Tree '{tree_name}' in '{os.path.basename(file_path)}' does not have 'BDT_Output' variable.\n")

def main(directory_path, output_file):
    root_files = [os.path.join(directory_path, filename) for filename in os.listdir(directory_path) if filename.endswith(".root")]
    for root_file in root_files:
        check_bdt_output(root_file, output_file)

if __name__ == "__main__":
    directory_path = "/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/bdt_minintup/v3_fullSys"
    output_file = "output.txt"
    main(directory_path, output_file)
    print(f"Results written to {output_file}")

