// ====================================================================================
// ====================================================================================
//  A to Z Guide: How to Compile and Run This C++ Script
//
//  This guide is for Linux and macOS. For Windows, you need to use WSL (Windows
//  Subsystem for Linux) or a tool like MinGW/MSYS2 because this script uses a
//  standard POSIX library (`glob.h`) which is not available in standard Windows C++.
//
//  STEP 1: Save this code
//          Save the entire block of code below into a file named 'file_search.cpp'.
//
//  STEP 2: Modify the path
//          Scroll down to the `main` function below. You MUST change the value of
//          the `folder_path` variable to the actual path on your computer where
//          the files are located. Make sure the path ends with a slash (/).
//
//  STEP 3: Open a terminal
//          Open your terminal (on Linux/macOS) and navigate to the directory
//          where you saved 'file_search.cpp'.
//
//  STEP 4: Compile the code
//          Run the following command in your terminal. This command uses the g++
//          compiler to turn your code into a runnable program.
//
//          g++ file_search.cpp -o file_search
//
//          - `g++` is the C++ compiler.
//          - `file_search.cpp` is the name of your source code file.
//          - `-o file_search` tells the compiler to create an executable file
//            named 'file_search'.
//
//  STEP 5: Run the program
//          After compilation is finished, run the executable with this command:
//
//          ./file_search
//
//          The script will then run, search for the files, and print the results
//          to your terminal.
//
// ====================================================================================
// ====================================================================================


// --- SECTION 1: Required Libraries ---
// These lines include the necessary libraries (headers) for our code to work.
#include <iostream>  // For input and output, like `cout`
#include <string>    // For using the `string` data type
#include <vector>    // For using the `vector` container (a dynamic array)
#include <glob.h>    // The crucial library for wildcard pattern matching (POSIX standard)
#include <string.h>  // Included for C-style string functions, good practice with glob.h


// --- SECTION 2: The Core Function ---
// This function finds files in a given folder that match a specific pattern.
// We have fixed the bug and the memory leak from the original code.
/**
 * @brief Searches for files in a directory that match a wildcard pattern.
 *
 * @param path The directory path to search in (e.g., "data/").
 * @param wildcardname The filename pattern to match (e.g., "*.root").
 * @return A vector of strings, each being the full path to a found file.
 */
std::vector<std::string> ReadFilesInFolder(const std::string& path, const std::string& wildcardname) {
    // 1. Create an empty vector to store the full paths of the files we find.
    std::vector<std::string> output_file_list;
    
    // 2. Combine the folder path and the wildcard pattern into one string.
    //    For example: "my_folder/*.txt"
    std::string full_pattern = path + wildcardname;
    
    // 3. Declare a `glob_t` structure. This is a special container that the
    //    `glob` function uses to store the results of its search.
    glob_t glob_result;

    // 4. Call the `glob` function to perform the search.
    //    - `full_pattern.c_str()`: The search pattern as a C-style string.
    //    - `GLOB_NOSORT`: A flag that tells `glob` not to sort the results, which can be faster.
    //    - `NULL`: An optional error function (we don't use it here).
    //    - `&glob_result`: A pointer to our results container.
    int return_code = glob(full_pattern.c_str(), GLOB_NOSORT, NULL, &glob_result);

    // 5. Check if the `glob` function encountered any errors.
    if (return_code != 0) {
        // If GLOB_NOMATCH is returned, it simply means no files were found.
        if (return_code == GLOB_NOMATCH) {
            std::cout << "No files found matching the pattern: " << full_pattern << std::endl;
        } else {
            // For other error codes, print an error message.
            std::cerr << "Error during glob search (code " << return_code << ") for pattern: " << full_pattern << std::endl;
        }
        // Return an empty list if there was an error or no match.
        return output_file_list; 
    }
    
    // 6. Loop through the list of found paths stored in `glob_result`.
    //    `gl_pathc` is the count of matched files.
    //    `gl_pathv` is an array of strings (char*) containing the paths.
    for (size_t i = 0; i < glob_result.gl_pathc; ++i) {
        // CORRECTED BUG: We now use the loop index 'i' to get each unique file path.
        // The original code always used index 0, which was a bug.
        output_file_list.push_back(glob_result.gl_pathv[i]);
        
        // This line prints each file as it's found (for debugging/verification).
        std::cout << "Found file: " << glob_result.gl_pathv[i] << std::endl;
    }

    // 7. IMPORTANT CLEANUP STEP: Free the memory.
    //    The `glob` function allocates memory to store the paths. We must
    //    call `globfree` to release this memory to prevent a memory leak.
    globfree(&glob_result);

    // 8. Return the final list of file paths.
    return output_file_list;
}


// --- SECTION 3: The Main Program ---
// This is the entry point of the script. It calls the function and handles the output.
int main() {
    // --- STEP 2 INSTRUCTIONS: MODIFY THIS PATH ---
    // You MUST change this string to the actual folder path on your computer.
    // Ensure the path ends with a directory separator (a slash /).
    std::string folder_path = "./"; // "user.jahahn.516245.MGPy8.DAOD_TOPQ1.e8470_a875_r10201_p5522.v12.2023-02-08_ljets_0_output_ttgamma_root/";
    
    // This is the wildcard pattern you want to search for.
    std::string wildcard_pattern = "*.root";

    // Inform the user about the search that is about to start.
    std::cout << "Starting search in folder: " << folder_path << " for files matching: " << wildcard_pattern << "\n" << std::endl;

    // Call our function to get the list of files.
    std::vector<std::string> file_list = ReadFilesInFolder(folder_path, wildcard_pattern);

    // Print a header for the final output.
    std::cout << "\n========================================\n";
    std::cout << "  FINAL LIST OF FILES FOUND (" << file_list.size() << " total)\n";
    std::cout << "========================================\n";
    
    // Check if the returned list is empty.
    if (file_list.empty()) {
        std::cout << "The search returned an empty list. No files were found in the specified path.\n";
    } else {
        // If files were found, loop through the list and print each filename.
        for (const auto& filename : file_list) {
            std::cout << "- " << filename << std::endl;
        }
    }

    // Indicate that the program finished successfully.
    return 0;
}
