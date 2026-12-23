#include<iostream>
#include<ncurses.h>
#include"display.hpp"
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

    initialize_screen();
 
    while(true){
       render_DashBoard(_SMI_);

       char input_key = read_key();

       if(input_key == 'q' || input_key == 'Q'){
        break;
       }

       if(input_key == 'r' || input_key == 'R' || input_key == KEY_RESIZE){
        continue;
       }


    }
    
    exit_screen();

    return 0;
}