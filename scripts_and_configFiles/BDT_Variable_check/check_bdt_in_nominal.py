import uproot
import os

def check_bdt_output(file_path):
    try:
        # Open the ROOT file and get the "nominal" TTree
        with uproot.open(file_path) as root_file:
            if "nominal" in root_file:
                tree = root_file["nominal"]

                # Check if "BDT_Output" variable exists in the tree
                if "BDT_Output" in tree:
                    return "YES"
                else:
                    return "NO"
            else:
                return "NO"

    except Exception as e:
        print(f"Error processing {file_path}: {e}")
        return "ERROR"

def main(directory_path):
    # Get a list of all ROOT files in the directory
    root_files = [filename for filename in os.listdir(directory_path) if filename.endswith(".root")]

    for root_file in root_files:
        file_path = os.path.join(directory_path, root_file)
        result = check_bdt_output(file_path)
        print(f"{root_file}: {result}")

if __name__ == "__main__":
    directory_path = "/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/bdt_minintup"  # Replace with your directory path
    main(directory_path)

