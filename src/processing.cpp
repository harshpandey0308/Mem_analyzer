/*
    The processing.cpp has a reponsibilities of observing each processes
    storing their states at each moment
    Its main aim includes :
      1. Calculating total memory used.
      2. finding average usage of memory for combined processes.
      3. finding % of total memory used by each processes.
      4. storing historical information of memory.
      5. calculate changes over time.
      6. comparing processes with each other.
*/

#include<fstream>
#include<iostream>
#include"processing.hpp"

using namespace std;

static size_t Memory_usage(size_t proc_size , const ProcessLogBook& _proc_log){
    uint64_t total_mem = 0;
  
    for(size_t i=0 ; i<proc_size ; i++){
      total_mem += _proc_log.procData[i].RSS_kb;
      //cout<<"total_mem "<<i+1<<" = "<<total_mem<<endl;
    }

    return total_mem;
}

static int mem_percentage(double& RAM_utilisation , const SystemMemoryInfo& _SMI_RAM){

    unsigned long int mem_used = _SMI_RAM.total_memory_kb - _SMI_RAM.available_memory_kb;

    //cout<<"Memory used : "<<mem_used<<" / TOTAL MEMORY : "<<_SMI_RAM.total_memory_kb<<'\n';

    RAM_utilisation = (static_cast<double>(mem_used)/static_cast<double>(_SMI_RAM.total_memory_kb))*100;

    return 0;
}

static unsigned long int swap_mem_utilization(const SystemMemoryInfo& _SMI_RAM){
    return (_SMI_RAM.total_swap_kb - _SMI_RAM.free_swap_kb);
}

static double _swap_mem_percentage_(SystemMemoryInfo &_SMI_RAM){
    return ((static_cast<double>(swap_mem_utilization(_SMI_RAM)) / _SMI_RAM.total_swap_kb)*100);
}

static void per_process_memory_consumption(size_t number_ofProcess, std::vector<ProcessData>& procdata , const SystemMemoryInfo& _smi_RAM){
  double per_process_memory = 0.0;
  
  cout<<"########## PER PROCESS MEMORY CONSUMPTION ############"<<'\n';
  for(size_t i=0 ; i<number_ofProcess ; i++){
    per_process_memory = (static_cast<double>(procdata[i].RSS_kb)/_smi_RAM.total_memory_kb)*100;
    cout<<"PID : "<<procdata[i].pid<<"              "<<per_process_memory<<"%"<<'\n';
  }
}

void preprocessing(size_t proc_arity , ProcessLogBook& _proc_log , SystemMemoryInfo& _smi_){
    size_t aggr_total_RSS = (Memory_usage(proc_arity , _proc_log))/1024; // this is the sum total of RSS of all the process running in the system , it does not proide actual physical memory used.

    double RAM_utilisation = 0.0;
    mem_percentage(RAM_utilisation , _smi_);

    unsigned long int swapped_memory = swap_mem_utilization(_smi_);
    
    cout<<"total swapped memory used : "<<swapped_memory<<'\n';

    double swap_mem_percentage = _swap_mem_percentage_(_smi_);
    cout<<"swapped memory percentage : "<<swap_mem_percentage<<"%"<<'\n';

    per_process_memory_consumption(proc_arity , _proc_log.procData , _smi_);

}