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

    mvprintw(5 , 10 , "welcome to the Mem_Analyzer");
    mvprintw(7 , 10 , "Press any key to exit the screen");

    refresh();
  
    getch();

    exit_screen();

    return 0;
}