# Name changes in config file
import sys
import os

def modify_config_file(argument):
    # Define the paths and filenames
    original_config_file = "process.config"  # Replace with the path to your original config file
    new_config_file = f"process_{argument}.config"

    try:
        with open(original_config_file, 'r') as file:
            filedata = file.read()

        # Modify Job and NtupleFiles names
        filedata = filedata.replace('Job: "ttbar_templates"', f'Job: "{argument}_templates"')
        filedata = filedata.replace('NtupleFiles: mc16*ttbar_FS4*', f'NtupleFiles: mc16*{argument}*')

        # Write the modified data to a new file
        with open(new_config_file, 'w') as file:
            file.write(filedata)

        # Run the shell commands
        os.system(f"trex-fitter n {new_config_file}")
        os.system(f"trex-fitter w {new_config_file}")
        os.system(f"trex-fitter d {new_config_file}")

        print(f"Config file modified and saved as {new_config_file}. TRExFitter commands executed.")
    except FileNotFoundError:
        print(f"Error: The file {original_config_file} was not found.")
    except Exception as e:
        print(f"An error occurred: {e}")

# Example usage: modify_config_file("Wjets")
# To use with command line arguments, you would call the function as follows:
# modify_config_file(sys.argv[1]) if len(sys.argv) > 1 else print("No argument provided")


# For demonstration, I'll call the function with a hardcoded argument "Wjets"
#modify_config_file("Wjets")

# To use with command line arguments, you would call the function as follows:
if len(sys.argv) > 1:
    modify_config_file(sys.argv[1])
else:
    print("No argument provided")

