#ifndef PROCESS_DATA_HPP
#define PROCESS_DATA_HPP

#include<unistd.h>
#include<cstdint>
#include<string>
#include<vector>
#include<iomanip>

#define PROC_ARITY 100

typedef struct Process_Identity{
       pid_t PID;        // Process ID
       std::tm process_time;                         // Helps to know the beginning of a process and also helps recognise to different process with same pid
}Process_Identity;

/*enum class ProcessState : char{
       running = 'R',            // Running/Runable - currently executing or ready to execute.
       sleeping = 'S',            // Interruptible sleep - waiting for an event;can be awakened by the signal 
       uninterruptable_sleep = 'D',            // Waiting for certain kernel operations , usually I/O
       stopped = 'T',            // Execution stopped , usually by a signal
       tracing_stop = 't',            // stopped by a debugger or tracing mechanism
       zombie = 'Z',            // Process has terminated but waiting for its parent process to collect its exit status
       dead = 'X',            // Process is dead , generally a transient state.
       idle = 'I',             // Idle kernel thread
       unknown = '?'
}ProcessState;*/

struct PerProcess_Usage{
       double per_process_mem_usage;
};

typedef struct ProcessData{
       pid_t pid;                            // Process PID 
       pid_t ppid;                           // process's parent id
       std::string proc_name;                      // process name
       char state;                     // process state

       uint64_t RSS_kb;                         // Resident Set Size - physical memory currently occupied by the process
       uint64_t Vmsize_kb;                      // Virtual Memory Size - total virtual address space acquired by the process
       uint64_t Vm_Swap_kb;
       uint64_t RSS_anon_kb;
       uint64_t Rss_File_kb;
       uint64_t Rss_Shmmem_kb;

       PerProcess_Usage ProcessMemory_usage;
}ProcessData;



struct SystemMemoryInfo{
       //########### RAM #############

       unsigned long int total_memory_kb;
       unsigned long int available_memory_kb;
       unsigned long int free_memory_kb;
       unsigned long int mem_used;
       double mem_usage;

       //########### SWAP ##############

       unsigned long int total_swap_kb;
       unsigned long int used_mem_kb;
       unsigned long int free_swap_kb;
       double swap_usage;
};


typedef struct ProcessLogBook{
       std::vector<Process_Identity> process_Identity;
       std::vector<ProcessData> procData;
}ProcessLogBook;

extern size_t nproc;

void _init_process_LogBook(ProcessLogBook& proc_log);

SystemMemoryInfo _RAM_info_collection(SystemMemoryInfo& _SMI_);

ProcessLogBook collect_process_memory(size_t proc_arity , ProcessLogBook& _proc_log);
       

#endif

