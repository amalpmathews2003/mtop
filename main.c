#include "cpu.h"
#include "memory.h"
#include "process.h"
#include <stdio.h>
#include <unistd.h>

int main(){
    read_cpu_stats();
    scan_proc_folder();
    while(1){

        printf("\033[H\033[J");
        printf("MTOP\n");

        read_cpu_stats();
        get_memory_usage();
        scan_proc_folder();
        sleep(1);
    }
}
