#include<iostream>
#include<cstdlib>
#include<fstream>
#include<vector>
#include<cstddef>
#include<string>
#include<cstring>
#include"../include/process_data.hpp"

using namespace std;

size_t nproc = 0;
RAM_INFO RAM_table{};

void extract_RAM_info(){

    std::ifstream RAM_("/proc/meminfo");
    if(!RAM_.is_open()){
        cerr<<"couldn't open meminfo"<<endl;
        return;
    }

    std::string key , unit;
    unsigned long int value;
/*
       total_memory;
       unsigned long int available_memory;
       unsigned long int total_swap;
       unsigned long int free_swap;
*/
    while(RAM_ >> key >> value >> unit){
        if(key == "MemTotal"){
            RAM_table.total_memory = value;
        }
        else if(key == "MemAvailable"){
            RAM_table.available_memory = value;
        }
        else if(key == "SwapTotal"){
            RAM_table.total_swap = value;
        }
        else if(key == "SwapFree"){
            RAM_table.free_swap = value;
        }
    }

    RAM_.close();
}

int extract_info( size_t proc_arity , Raw_Data (&process_log)[]){
    //int count = 0;

    system("touch new.txt && ps -eo pid=,etimes= > new.txt");

    std::ifstream file("new.txt");

    //std::vector<int> pid;
    

    std::vector<Process_Identity> proc_info;
    proc_info.resize(proc_arity);
    size_t proc_count = 0;

    while(proc_count < proc_arity && file >> proc_info[proc_count].PID >> proc_info[proc_count].e_time){
        if(proc_info[proc_count].e_time == 0){
           proc_info.erase(proc_info.begin() + proc_count);
           continue;
        }
        proc_count++;
    }

    cout<<"PID"<<"     "<<"ELAPSED"<<endl;
    for(size_t i=0 ; i<proc_count ; i++){
        cout<<proc_info[i].PID<<"      "<<proc_info[i].e_time<<'\n';
    }

    system("touch info.txt");

    for(size_t i=0 ; i<proc_count ; i++){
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

            string value;
        
            value = info_line.substr(i);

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

