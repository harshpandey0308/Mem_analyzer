#include<iostream>
#include"process_data.hpp"
#include"processing.hpp"

using namespace std;

#define PROC_ARITY 100

int main(){
    ProcessLogBook _proc_log{};

    SystemMemoryInfo _SMI_{0 , 0 , 0 , 0};

    collect_process_memory(PROC_ARITY , _proc_log);
    _SMI_ = _RAM_info_collection(_SMI_);

    preprocessing(nproc , _proc_log , _SMI_);

    return 0;
}