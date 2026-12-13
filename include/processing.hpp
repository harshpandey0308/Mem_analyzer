#ifndef PROCESSING_HPP
#define PROCESSING_HPP

#include<iostream>
#include"../include/process_data.hpp"

size_t Memory_usage(size_t proc_size , const Raw_Data (&mem_info)[proc_size]);

void preprocessing(size_t proc_arity , Raw_Data (&process_log)[proc_arity]);

#endif