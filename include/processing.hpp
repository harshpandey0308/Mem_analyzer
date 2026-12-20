#ifndef PROCESSING_HPP
#define PROCESSING_HPP

#include"process_data.hpp"

size_t Memory_usage(size_t proc_size , const Process_LogBook& _proc_data);

void preprocessing(size_t proc_arity , Process_LogBook& _proc_data , SystemMemoryInfo& _smi_);

#endif