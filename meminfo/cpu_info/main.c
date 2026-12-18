#include <stdio.h>
#include <string.h>

int main(){
    FILE *f = fopen("/proc/cpuinfo","r");
    if(f == NULL){
        perror("Erreur");
        return -1;
    }
    char ligne[120] = {0};
    int i = 0;
    while(fgets(ligne,sizeof(ligne),f) != NULL){
        //printf("taille ligne = %lu\n",strlen(ligne));
        if(strncmp("model name",ligne,10) == 0){
            printf("model name:");
            //ligne[strlen(ligne)] = '\0';
            char *str = strstr(ligne,":");
            printf("%s\n",str+1);
            i++;

        }
        if(strncmp("cpu MHz",ligne,7) == 0){
            //ligne[strlen(ligne)] = '\0';
            printf("cpu MHz:");
            char *str = strstr(ligne,":");
            printf("%s\n",str+1);
            i++;
        }
        if(i == 2)break;
    }
}