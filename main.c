#include "cpu.h"
#include <stdio.h>
#include <unistd.h>

int main(){
    while(1){
        printf("MTOP\n");

        read_cpu_stats();
        sleep(1);
        // break;
    }
}
