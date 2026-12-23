#include"display.hpp"
#include"processing.hpp"
#include<ncurses.h>

void initialize_screen(){
    initscr();      //initialize the screen

    noecho();       // disable automatic echoing of keyboard input

    cbreak();       // allow immediate keyboard input without waiting for enter  

    curs_set(0);       // hide the cursor
}

void render_DashBoard(const SystemMemoryInfo& _smi_){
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

    mvprintw(7, 3, "RAM");
    mvprintw(8, 5, "Total     : %lu MiB" , _smi_.total_memory_kb);
    mvprintw(9, 5, "Used      : -- MiB");
    mvprintw(10, 5, "Available : -- MiB");
    mvprintw(11, 5, "Usage     : -- %%");

    mvprintw(7, 42, "SWAP");
    mvprintw(8, 44, "Total     : -- MiB");
    mvprintw(9, 44, "Used      : -- MiB");
    mvprintw(10, 44, "Free      : -- MiB");
    mvprintw(11, 44, "Usage     : -- %%");mvprintw(7, 42, "SWAP");
    mvprintw(8, 44, "Total     : -- MiB");
    mvprintw(9, 44, "Used      : -- MiB");
    mvprintw(10, 44, "Free      : -- MiB");
    mvprintw(11, 44, "Usage     : -- %%");

    mvhline(18 , 1 , ACS_HLINE , cols-2);

    mvprintw(20 , 2 , "Process information will appear here.");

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
