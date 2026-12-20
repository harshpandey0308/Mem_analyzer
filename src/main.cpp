#include<iostream>
#include"../include/process_data.hpp"
#include"../include/processing.hpp"

using namespace std;

#define PROC_ARITY 100

int main(){
    

    collect_process_memory(PROC_ARITY , procData);

    preprocessing(nproc , process_log);

    return 0;
}