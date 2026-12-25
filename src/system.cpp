#include<iostream>
#include<cstdlib>
#include<fstream>
#include<vector>
#include<cstddef>
#include<string>
#include<cstring>
#include"process_data.hpp"

using namespace std;

size_t nproc{0};

SystemMemoryInfo _RAM_info_collection(SystemMemoryInfo& _SMI_){
    std::ifstream MEM_INFO("/proc/meminfo");     // Reading through /proc/meminfo
    if(!MEM_INFO.is_open()){                     // Checking whether file open or not
        cerr<<"couldn't open meminfo"<<endl;
        exit(EXIT_FAILURE);
    }

    std::string key , unit;                     //Key resembles different memory parameter in the MEM_INFO file
    unsigned long int value;                    // unit resembles the scale for memory , which is KiloBytes here and value is the data or amount for the different keys
/*
       total_memory;
       unsigned long int available_memory;
       unsigned long int total_swap;
       unsigned long int free_swap;
*/
    while(MEM_INFO >> key >> value >> unit){
        if(key == "MemTotal:"){
            _SMI_.total_memory_kb = value;
        }
        else if(key == "MemAvailable:"){
            _SMI_.available_memory_kb = value;
        }
        else if(key == "MemFree"){
            _SMI_.free_memory_kb = value;
        }
        else if(key == "SwapTotal:"){
            _SMI_.total_swap_kb = value;
        }
        else if(key == "SwapFree:"){
            _SMI_.free_swap_kb = value;
        }
    }

    MEM_INFO.close();

    return _SMI_;
}

ProcessLogBook collect_process_memory( size_t proc_arity , ProcessLogBook& processLog){
    
    system("touch new.txt && ps -eo pid=,lstart= > new.txt");    // retrieving process ID and start_clock_time
    std::ifstream file("new.txt");                               // storing retieved values inside the new.txt file

    // vector which stores the Process_Identity structure as an element
    // basically it stores the PID and starting time for each process.

    processLog.process_Identity.resize(proc_arity);
    processLog.procData.resize(proc_arity);

    size_t proc_count = 0;
    std::string timestamp = " ";
    while(proc_count < proc_arity && file >> processLog.process_Identity[proc_count].PID && std::getline(file >> std::ws , timestamp)){
        std::istringstream stream(timestamp);

        stream >> std::get_time(&processLog.process_Identity[proc_count].process_time , "%a %b %d %H:%M:%S %Y");
        proc_count++;
    }

    system("touch info.txt");                             //creating file for storing Memory details for each process.

    for(size_t i=0 ; i<proc_count ; i++){
        std::string command = "grep -E '^(Name|Pid|PPid|State|VmRSS|VmSize|VmSwap|RssAnon|RssFile|RssShmem):' /proc/" + std::to_string(processLog.process_Identity[i].PID) + "/status >> info.txt";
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
                processLog.procData[nproc].proc_name = value;    
            }
            else if(word == "Pid"){
                try{
                    processLog.procData[nproc].pid = static_cast<pid_t>(std::stoi(value));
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
                    processLog.procData[nproc].ppid = static_cast<pid_t>(std::stoi(value));
                }
                catch(const std::invalid_argument e){
                    cerr<<"Invalid argument [ "<<value<<" ]"<<endl;
                }
                catch(const std::out_of_range e){
                    cerr<<"Integer is invalid [ "<<value<<" ]"<<endl;
                }
                
            }
            else if(word == "State"){
                processLog.procData[nproc].state = value[0];
            }
            else if(word == "VmRSS"){
                processLog.procData[nproc].RSS_kb = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "VmSize"){
                processLog.procData[nproc].Vmsize_kb = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "VmSwap"){
                processLog.procData[nproc].Vm_Swap_kb = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "RssAnon"){
                processLog.procData[nproc].RSS_anon_kb = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "RssFile"){
                processLog.procData[nproc].Rss_File_kb = static_cast<uint64_t>(std::stoll(value));
            }
            else if(word == "RssShmem"){
                processLog.procData[nproc].Rss_Shmmem_kb = static_cast<uint64_t>(std::stoll(value));
            }
        }

        nproc++;

        cout<<"############ Process:"<<(i+1)<<"##############"<<endl;
        cout<<'\n';

        cout<<"PROCESS PID : "<<processLog.procData[i].pid<<endl<<"PPID : "<<processLog.procData[i].ppid<<endl;
        cout<<"VMRSS : "<<processLog.procData[i].RSS_kb<<endl<<"VmSIZE : "<<processLog.procData[i].Vmsize_kb<<endl;

        files.close();

        system("truncate -s 0 info.txt");

    }

    //cout<<"nproc : "<<nproc<<endl;
    
    file.close();

    return processLog;
}

