#ifndef MONITORING_HPP
#define MONITORING_HPP

#include"process_data.hpp"

struct ProcessMonitor{
    pid_t pid;
    std::tm time_stamp;
    unsigned long int RSS_sample;
};

void _init_table(std::vector<ProcessMonitor>& proc_SampleTable);

void insert_process(std::vector<ProcessMonitor>& proc_SampleTable , ProcessLogBook& proc_LogBook);

void print_sample_table(std::vector<ProcessMonitor>& proc_sampleTable);

#endif