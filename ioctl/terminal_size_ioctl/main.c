#include <stdio.h>
#include <sys/ioctl.h>
#include <linux/input.h>
#include <termios.h>
#include <unistd.h>

struct winsize w;

int main(){
    ioctl(STDOUT_FILENO,TIOCGWINSZ,&w);
    printf("Colonnes: %d, Lignes: %d\n", w.ws_col, w.ws_row);
    
}