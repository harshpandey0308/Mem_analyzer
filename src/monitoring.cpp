#include"monitoring.hpp"
#include"process_data.hpp"
#include<iostream>
#include<vector>

using namespace std;

#define MAX_SAMPLE 5
static int sample_size{0};

void _init_table(std::vector<ProcessMonitor>& proc_SampleTable){
   proc_SampleTable = {};

   proc_SampleTable.resize(MAX_SAMPLE);
}

void insert_process(std::vector<ProcessMonitor>& proc_SampleTable , ProcessLogBook& proc_LogBook){

   if(sample_size < MAX_SAMPLE){
      proc_SampleTable[sample_size].pid = proc_LogBook.process_Identity[sample_size].PID;
      proc_SampleTable[sample_size].time_stamp = proc_LogBook.process_Identity[sample_size].process_time;
      proc_SampleTable[sample_size].RSS_sample = proc_LogBook.procData[sample_size].RSS_kb;

      sample_size++;
   }

}

void print_sample_table(std::vector<ProcessMonitor>& proc_sampleTable){
   for(int i=0 ; i<MAX_SAMPLE ; i++){
      cout<<"PID : "<<proc_sampleTable[i].pid<<'\n';
      cout<<"Time-Stamp : "<<proc_sampleTable[i].time_stamp.tm_hour<<":"<<proc_sampleTable[i].time_stamp.tm_min<<":"<<proc_sampleTable[i].time_stamp.tm_sec<<'\n';
      cout<<"RSS : "<<proc_sampleTable[i].RSS_sample<<'\n';
   }
}