#include<iostream>
#include"../include/process_data.hpp"
#include"../include/processing.hpp"

using namespace std;

#define PROC_ARITY 100

int main(){
    Raw_Data process_log[PROC_ARITY];

    extract_info(PROC_ARITY , process_log);

    preprocessing(PROC_ARITY , process_log);

    return 0;
}