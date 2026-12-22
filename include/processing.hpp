#ifndef PROCESSING_HPP
#define PROCESSING_HPP

#include"process_data.hpp"

static size_t Memory_usage(size_t proc_size , const ProcessLogBook& _proc_data);

static int mem_percentage(double& RAM_utilisation , const SystemMemoryInfo& _SMI_RAM);

void preprocessing(size_t proc_arity , ProcessLogBook& _proc_data , SystemMemoryInfo& _smi_);

#endif