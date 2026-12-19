#include<iostream>
#include<cstdlib>
#include<fstream>
#include<vector>
#include<cstddef>
#include<string>
#include<cstring>
#include"../include/process_data.hpp"

using namespace std;

SystemMemoryInfo extract_RAM_info(){
    SystemMemoryInfo _SMI_{};                     //Initialize the Structure for storing Memory information

    std::ifstream MEM_INFO("/proc/meminfo");     // Reading through /proc/meminfo
    if(!MEM_INFO.is_open()){                     // Checking whether file open or not
        cerr<<"couldn't open meminfo"<<endl;
        return;
    }

    std::string key , unit;                     //Key resembles different memory parameter in the MEM_INFO file
    unsigned long int value;                    // unit resembles the scale for memory , which is KiloBytes here and value is the data or amount for the different keys
/*
       total_memory;
       unsigned long int available_memory;
       unsigned long int total_swap;
       unsigned long int free_swap;
*/
    while(RAM_ >> key >> value >> unit){
        if(key == "MemTotal"){
            _SMI_.total_memory = value;
        }
        else if(key == "MemAvailable"){
            _SMI_.available_memory = value;
        }
        else if(key == "SwapTotal"){
            _SMI_.total_swap = value;
        }
        else if(key == "SwapFree"){
            _SMI_.free_swap = value;
        }
    }

    MEM_INFO.close();

    return _SMI_;
}

ProcessLogBook collect_process_memory( size_t proc_arity , Raw_Data (&process_log)[]){
    size_t nproc{0};
    system("touch new.txt && ps -eo pid=,etimes= > new.txt");    // retrieving process ID and start_clock_time

    std::ifstream file("new.txt");                  // storing retieved values inside the new.txt file

    std::vector<Process_Identity> proc_info;       // vector which stores the Process_Identity structure as an element
    proc_info.resize(proc_arity);                  //basically it stores the PID and starting time for each process.


    while(proc_count < proc_arity && file >> proc_info[proc_count].PID >> proc_info[proc_count].e_time){
        if(proc_info[proc_count].e_time == 0){                         // checking whether the process has started or not
           proc_info.erase(proc_info.begin() + proc_count);            //if not , erase the PID of that process from the vector-array
           continue;
        }
    }

    cout<<"PID"<<"     "<<"ELAPSED"<<endl;
    for(size_t i=0 ; i<proc_info.size() ; i++){
        cout<<proc_info[i].PID<<"      "<<proc_info[i].e_time<<'\n';
    }

    system("touch info.txt");                             //creating file for storing Memory details for each process.

    for(size_t i=0 ; i<proc_info.size() ; i++){
        std::string command = "grep -E '^(Name|Pid|PPid|State|VmRSS|VmSize|VmSwap|RssAnon|RssFile|RssShmem):' /proc/" + std::to_string(proc_info[i].PID) + "/status >> info.txt";
        system(command.c_str());

        std::ifstream files("info.txt");
        std::string info_line;
        
        while(std::getline(files , info_line)){
            size_t len = info_line.length();
            string word;
            size_t i = 0;
            size_t pos = info_line.find(':');
            
            if(pos == string::npos){
                continue;
            }

            word = info_line.substr(0 , pos);

            i=pos+1;
            while(info_line.at(i) == ' '){
                i++;
            }

            string value = info_line.substr(i);

            size_t start = value.find_first_not_of("\t");

            if(start == string::npos){
                continue;
            }

            value = value.substr(start);

            if(word == "Name"){
                process_log[nproc].proc_name = value;    
            }
            else if(word == "Pid"){
                try{
                    process_log[nproc].pid = static_cast<pid_t>(std::stoi(value));
                }
                catch(const std::invalid_argument e){
                    cerr<<"Invalid integer [ "<<value<<" ]"<<endl;
                }
                catch(const std::out_of_range e){
                    cerr<<"Integer Out of range [ "<<value<<" ]"<<endl;
                }
            }
            else if(word == "PPid"){
                try{
                    process_log[nproc].ppid = static_cast<pid_t>(std::stoi(value));
                }
                catch(const std::invalid_argument e){
                    cerr<<"Invalid argument [ "<<value<<" ]"<<endl;
                }
                catch(const std::out_of_range e){
                    cerr<<"Integer is invalid [ "<<value<<" ]"<<endl;
                }
                
            }
            else if(word == "State"){
                process_log[nproc].state = value[0];
            }
            else if(word == "VmRSS"){
                process_log[nproc].RSS = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "VmSize"){
                process_log[nproc].Vmsize = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "VmSwap"){
                process_log[nproc].Vm_Swap = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "RssAnon"){
                process_log[nproc].RSS_anon = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "RssFile"){
                process_log[nproc].Rss_File = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "RssShmem"){
                process_log[nproc].Rss_Shmmem = static_cast<uint64_t>(std::stoll(value));
            }
        }

        nproc++;

        cout<<"############ Process:"<<(i+1)<<"##############"<<endl;
        cout<<'\n';

        cout<<"PROCESS PID : "<<process_log[i].pid<<endl<<"PPID : "<<process_log[i].ppid<<endl;
        cout<<"VMRSS : "<<process_log[i].RSS<<endl<<"VmSIZE : "<<process_log[i].Vmsize<<endl;

        files.close();

        system("truncate -s 0 info.txt");

    }

    //cout<<"nproc : "<<nproc<<endl;
    
    file.close();

    return 0;
}

