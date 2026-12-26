#ifndef DISPLAY_HPP
#define DISPLAY_HPP

#include"processing.hpp"

void initialize_screen();

void exit_screen();

void render_DashBoard(const SystemMemoryInfo& _smi_ , const ProcessLogBook& proce_LogBook);

int read_key();

#endif