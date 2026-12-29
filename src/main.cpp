#include<iostream>
#include<ncurses.h>
#include"display.hpp"
#include"process_data.hpp"
#include"processing.hpp"
#include"monitoring.hpp"

using namespace std;

#define PROC_ARITY 100

int main(){

    int count = 0;

    while(count < 3){
        ProcessLogBook _proc_log{};

        SystemMemoryInfo _SMI_{0};

        collect_process_memory(PROC_ARITY , _proc_log);
        _SMI_ = _RAM_info_collection(_SMI_);

        preprocessing(nproc , _proc_log , _SMI_);

        std::vector<std::vector<ProcessMonitor>> all_monitor = {};
        all_monitor.resize(nproc);

        for(int i=0 ; i<nproc ; i++){
            std::vector<ProcessMonitor> _proc_monitor;

            _init_table(_proc_monitor);

            insert_process(_proc_monitor , _proc_log);

            all_monitor.push_back(_proc_monitor);

            print_sample_table(_proc_monitor);
        }

        initialize_screen();
    
        while(true){
        render_DashBoard(_SMI_ , _proc_log);

        char input_key = read_key();

        if(input_key == 'q' || input_key == 'Q'){
            break;
        }

        if(input_key == 'r' || input_key == 'R' || input_key == KEY_RESIZE){
            continue;
        }


        }
        
        exit_screen();

        count++;
    }
    

    return 0;
}