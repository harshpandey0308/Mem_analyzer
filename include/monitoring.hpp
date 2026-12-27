#ifndef MONITORING_HPP
#define MONITORING_HPP

#include"process_data.hpp"

struct ProcessMonitor{
    std::vector<Process_Identity> process;
    std::vector<unsigned long int> RSS_;
};

#endif