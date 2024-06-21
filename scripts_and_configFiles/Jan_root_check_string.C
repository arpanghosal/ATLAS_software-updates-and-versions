// This script is by Jan (untested)

    #include<glob.h>


    vector<string> ReadFilesInFolder(string path, string wildcardname){
    vector<string> output;
    string str=path;str+=wildcardname;
    glob_t globresults;
    cout<<"gen container"<<endl;

    glob(&str[0],GLOB_NOSORT, NULL, &globresults );
    cout<<"glob nr"<<globresults.gl_pathc<<endl;
    unsigned int i=0;
    while(i<globresults.gl_pathc){
    output.push_back(globresults.gl_pathv[0]);
    cout<<"Production of file list: Found "<<globresults.gl_pathv[i]<<endl;
    i++;
    }
    return output;
    
}


Usage : 


vector<string>temp=ReadFilesInFolder("user.jahahn.516245.MGPy8.DAOD_TOPQ1.e8470_a875_r10201_p5522.v12.2023-02-08_ljets_0_output_ttgamma_root/","*.root");
                for(unsigned int i=0;i<temp.size();i++){stringlist.push_back(temp[i]);};temp.clear();
