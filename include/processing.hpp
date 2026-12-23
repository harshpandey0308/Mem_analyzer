#ifndef PROCESSING_HPP
#define PROCESSING_HPP

#include"process_data.hpp"

static size_t Memory_usage(size_t proc_size , const ProcessLogBook& _proc_data);

static int mem_percentage(double& RAM_utilisation , const SystemMemoryInfo& _SMI_RAM);

static unsigned long int swap_mem_utilization(const SystemMemoryInfo& _SMI_RAM);

static double _swap_mem_percentage_(SystemMemoryInfo &_SMI_RAM);

static void per_process_memory_consumption(size_t number_ofProcess, std::vector<ProcessData>& procdata , const SystemMemoryInfo& _smi_RAM);

void preprocessing(size_t proc_arity , ProcessLogBook& _proc_data , SystemMemoryInfo& _smi_);

#endif