#include<iostream>
#include"process_data.hpp"
#include"processing.hpp"

using namespace std;

#define PROC_ARITY 100

int main(){
    Process_LogBook _proc_log{};
    SystemMemoryInfo _SMI_{};

    collect_process_memory(PROC_ARITY , _proc_log);
    _SMI_ = _RAM_info_collection(_SMI_);

    preprocessing(nproc , _proc_log , _SMI_);

    return 0;
}