#include <linux/ioctl.h>
#include <stdio.h>
#include <linux/input.h>
#include <fcntl.h>

int main(){
    int fd = open("/dev/input/event4",O_RDONLY);
    if(fd < 0){
        printf("Erreur fd\n");
        return -1;
    }
    char name[256] = {0};
    /*int ioctrol =*/ ioctl(fd,EVIOCGNAME(sizeof(name)),name);
    printf("%s\n",name);
}