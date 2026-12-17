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

#include"../include/processing.hpp"

using namespace std;

size_t Memory_usage(size_t proc_size , const Raw_Data (&mem_info)[]){
  uint64_t total_mem = 0;
  
  for(size_t i=0 ; i<proc_size ; i++){
    total_mem += mem_info[i].RSS;
    //cout<<"total_mem "<<i+1<<" = "<<total_mem<<endl;
  }

  return total_mem;
}

double mem_percentage(size_t nproc , size_t agg_memory){
  std::ifstream mem_info("/proc/meminfo");

  if(!mem_info.is_open()){
    std::cerr<<"Unable to open mem_info"<<'\n';
    return 
  }
}

void preprocessing(size_t proc_arity , Raw_Data (&process_log)[]){
  
  size_t proc_size = proc_arity;
  size_t aggr_total_RSS = (Memory_usage(proc_size , process_log))/1024; // this is the sum total of RSS of all the process running in the system , it does not proide actual physical memory used.


  cout<<"Total memory used in the system : "<<aggr_total_RSS<<endl;
}