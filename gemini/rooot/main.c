#include <stdlib.h>
#include <stdio.h>

int main(){
    //38373635
    long tl = strtol("0xdeadbeef",NULL,0);
    printf("%lu\n",tl);
    printf("%lx\n",tl);
}