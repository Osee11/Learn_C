#include <linux/input.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

struct input_event ev;

int main(){
    int fd = open("/dev/input/event4",O_RDONLY);
    if(fd < 0){
        printf("Erreur open\n");
        return -1;
    }
    printf("Allez y\n");
    while(1){
    ssize_t nb = read(fd,&ev,sizeof(ev));
    if(nb < 0){
        printf("Lecture impossible\n");
        return -1;
    }
    if(nb != sizeof(ev)){
        printf("Lecture partielle,Erreur\n");
        return -1;
    }
    if(ev.type == EV_KEY && ev.value == 1){
        printf("Time: %ld\nType: %u\nCode: %u\nValue: %d\n",(long)ev.time.tv_sec,ev.type,ev.code,ev.value);
    }

    if(ev.code == 16){
        printf("Break en courss\n");
        break;
    }
}
    return 0;
}