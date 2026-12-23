#include"display.hpp"
#include<ncurses.h>

void initialize_screen(){
    initscr();      //initialize the screen

    noecho();       // disable automatic echoing of keyboard input

    cbreak();       // allow immediate keyboard input without waiting for enter  

    curs_set(0);       // hide the cursor
}

void exit_screen(){
    endwin();
}
