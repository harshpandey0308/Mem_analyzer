#include"display.hpp"
#include"processing.hpp"
#include<ncurses.h>

void initialize_screen(){
    initscr();      //initialize the screen

    start_color();   //add color functionality

    noecho();       // disable automatic echoing of keyboard input

    cbreak();       // allow immediate keyboard input without waiting for enter  

    curs_set(0);       // hide the cursor
}

void render_DashBoard(const SystemMemoryInfo& _smi_ , const ProcessLogBook& proc_LogBook){
    int rows , cols;

    getmaxyx(stdscr , rows , cols);

    clear();

    if(rows < 24 || cols < 80){
       mvprintw(0 , 0 , "Please enlarge your terminal.");
       refresh();
       return;
    }

    mvprintw(1 , 2 , "Mem_Analyzer V-1.0");
    mvprintw(2 , 2 , "Linux Memory Monitor");

    mvhline(3 , 1 , ACS_HLINE , cols-2);

    mvvline(7 , 2 , '|' , 9);
    mvhline(6 , 3 , '_' , 29);
    mvprintw(7, 15, "RAM");
    mvhline(8 , 3 , '-' , 29);
    mvprintw(9, 5, "Total     : %lu MiB" , _smi_.total_memory_kb/1024);
    mvhline(10 , 3 , '-' , 29);
    mvprintw(11, 5, "Used      : %lu MiB",_smi_.mem_used/1024);
    mvhline(12 , 3 , '-' , 29);
    mvprintw(13, 5, "Available : %lu MiB",_smi_.available_memory_kb/1024);
    mvhline(14 , 3 , '-' , 29);
    mvprintw(15, 5, "Usage     : %.2f %s",_smi_.mem_usage,"%");
    mvhline(16 , 3 , ACS_HLINE , 29);

    mvvline(7 , 31 , '|' , 9);

    mvvline(7 , 32 , '|' , 10);
    mvhline(6, 33 , '_' , 30);
    mvprintw(7, 48, "SWAP");
    mvhline(8 , 33 , ACS_HLINE , 30);
    mvprintw(9, 34, "Total     : %lu MiB",_smi_.total_swap_kb/1024);
    mvhline(10 , 33 , '-' , 30);
    mvprintw(11, 34, "Used      : %lu MiB",_smi_.used_mem_kb/1024);
    mvhline(12 , 33 , '-' , 30);
    mvprintw(13, 34, "Free      : %lu MiB",_smi_.free_swap_kb/1024);
    mvhline(14 , 33 , '-' , 30);
    mvprintw(15, 34, "Usage     : %.2f %s",_smi_.swap_usage , "%");
    mvhline(16 , 33 , ACS_HLINE , 30);
    mvvline(7 , 62 , '|' , 10);

    mvhline(18 , 1 , ACS_HLINE , cols-2);

    mvprintw(20 , 1 , "################################## Process Memory Details. #####################################");

    mvvline(22 , 1 , '|' , 10);
    mvhline(22 , 1 , '-' , 60);
    mvprintw(23 , 2 , "PID");
    mvhline(24 , 1 , '-' , 60);

    int rows_num = 25;
    for(int i=0 ; i<8 ; i++){
        mvprintw(rows_num , 3 , "%d\n" , proc_LogBook.procData[i].pid);
        mvprintw(rows_num , 14 , "%s\n" , proc_LogBook.procData[i].proc_name.c_str());
        mvprintw(rows_num , 32 , "%lu\n", proc_LogBook.procData[i].RSS_kb);
        mvprintw(rows_num , 51 , "%.2f\n",proc_LogBook.procData[i].ProcessMemory_usage.per_process_mem_usage);

        rows_num++;
    }

    mvvline(23 , 10 , '|' , 10);
    mvprintw(23 , 14 , "Process Name");
    mvvline(23 , 30 , '|' , 10);
    mvprintw(23 , 33 , "RSS");
    mvvline(23, 45 , '|' , 10);
    mvprintw(23 , 49 , "Mem%");



    mvhline(rows-3 , 1 , ACS_HLINE , cols-2);

    mvprintw(rows-2 , 2 , "UP/DOWN: Navigate       R: REFRESH      Q: QUIT");

    refresh();

}

int read_key(){
    return getch();
}

void exit_screen(){
    endwin();
}
