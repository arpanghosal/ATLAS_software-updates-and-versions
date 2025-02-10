#!/usr/bin/env python
import os

debug = True

def diff_folder2_folder1(folder2, folder1):
  return_list = []
  for file in folder2:
    print(file)
    if file not in set(folder1):
      return_list.append(file)
  if(debug): print(return_list)
  return return_list

# this returns 'path' when path/file is provided
def get_only_dir_name(path):
    splitted_path = path.split("/")
    return splitted_path[0]

def list_write_in_file(input_list, filename):
    f = open(filename,'w')
    f.write("#!/usr/bin/env bash \n")
    for cmd in input_list:
      f.write(f"{cmd} \n")

    f.close()


class CompareFolders():
    def __init__(self,folder1, folder2):
        self.folder1 = folder1
        self.folder2 = folder2
        self.list_of_files_folder1 = self.get_list_of_files_in_folder(self.folder1)
        #if(debug): print(self.list_of_files_folder1)
        self.list_of_files_folder2 = self.get_list_of_files_in_folder(self.folder2)
        #if(debug): print(f"{self.list_of_files_folder2}")
        self.merge_script_strings = []

    def get_list_of_files_in_folder(self, folder):
        # walk through directory
        return_list = []
        for root, dirs, files in os.walk(folder):
            for file in files:
                path = os.path.join(root, file)
                split_path = path.split("/")
                #print(f"{split_path[len(split_path) - 2]}/{split_path[len(split_path) - 1]}")
                return_list.append(f"{split_path[len(split_path) - 2]}/{split_path[len(split_path) - 1]}")
        return return_list

    def create_merge_script(self):
        return_list = []
        #files_present_in_folder2_not_in_foldr1 = list(set(self.list_of_files_folder2) - set(self.list_of_files_folder1)) # this contains path/file of missing file
        files_present_in_folder2_not_in_foldr1 = diff_folder2_folder1(self.list_of_files_folder2, self.list_of_files_folder1 )# this contains path/file of missing file
        if(debug): print(files_present_in_folder2_not_in_foldr1)
        for file in files_present_in_folder2_not_in_foldr1:
            folder = get_only_dir_name(file)
            cmd = f"mkdir -p {self.folder1}/{folder}; cp {self.folder2}/{file} {self.folder1}/{folder}/ "
            print(cmd)
            return_list.append(cmd)
        if(debug): print(return_list)
        return return_list

if __name__ == '__main__':
    # folder1 in which file will be added if one file present in folder2 but not in folder1
    #folder1 = "~/eos/physics_analysis/tty/Dilepton/Unfolding_samples/tmp/Unfolding_inputs_v12_vHTCondor_splitted_by_processes_v1/"
    folder1 = "/eos/home-b/bmondal/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v4/tty_CR/"
    #folder2 = "~/eos/physics_analysis/tty/Dilepton/Unfolding_samples/Unfolding_inputs_v12_v3_splitted_by_processes/"
    folder2 = "/eos/home-b/bmondal/physics_analysis/tty/ljet/Unfolding_samples/Unfolding_inputs_v12_v5/tty_CR/"
    #folder1 = "test1/"
    #folder2 = "test2/"
    compare = CompareFolders(folder1, folder2)
    commandlist = compare.create_merge_script()
    list_write_in_file(commandlist, "command_tty_CR.sh")


