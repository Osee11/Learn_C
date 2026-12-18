#include <linux/input.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

struct input_event inp;
int main(){
    int fd = open("/dev/input/event4",O_RDONLY);
    if(fd < 0){
        printf("Erreur open\n");
        return -1;
    }
    while(1){
        ssize_t nb_lus = read(fd,&inp,sizeof(inp));
        if(nb_lus < 0){
            printf("Erreur read\n");
            return -1;
        }
        if(nb_lus != sizeof(inp)){
            printf("Lecture partielle,%ld au lieu de %zu",nb_lus,sizeof(inp));
            return -1;
        }
        if(inp.type == EV_KEY && inp.value == 1){
        printf("Time: %ld\nType: %u\nCode: %u\nValue: %d\n",(long)(inp.time.tv_sec),inp.type,inp.code,inp.value);
        }
        if(inp.code == 16){
            printf("Retour\n");
            break;
        }
        //printf("\n");
    }
    return 0;
}

/*
struct input_event{
    struct timeval time;  // timestamp
    unsigned short type;  // type d'événement
    unsigned short code;  // quel bouton/touche
    int value;            // 1=appui, 0=relâche, 2=répétition
}
*/