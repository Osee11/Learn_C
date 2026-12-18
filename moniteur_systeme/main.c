#define _GNU_SOURCE
#include "monitor.h"
#include <signal.h>
#include <stdlib.h>

void handle(){
    printf("\nArret moniteur\n");
    exit(0);
}

int main(){
    struct sigaction s;
    sigemptyset(&s.sa_mask);
    s.sa_flags = 0;
    s.sa_handler = handle;
    sigaction(SIGINT,&s,NULL);
    lancer_monitor();
}