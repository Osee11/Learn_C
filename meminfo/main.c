#include <stdio.h>
#include <string.h>

int main(){
    FILE *f = fopen("/proc/meminfo","r");
    if(f == NULL){
        perror("Erreur");
        return -1;
    }
    char ligne[200] = {0};

    while(fgets(ligne,sizeof(ligne),f)){
        if(strstr(ligne,"MemTotal") ||strstr(ligne,"MemAvailable") || strstr(ligne,"MemFree")){
            printf("%s\n",ligne);
        }
        /*if(strncmp(ligne, "MemFree:", 8) == 0){
            printf("%s\n",ligne);
        }*//*
        Un seul détail — strstr(ligne, "MemFree") matche aussi MemFreeSwap si cette ligne existe dans /proc/meminfo. Sur ton système ça passe, mais pour être précis tu peux utiliser strncmp sur le début de la ligne :
        cif(strncmp(ligne, "MemFree:", 8) == 0)
        Comme ça tu ne matches que la ligne qui commence exactement par MemFree:.
        */
    }

    fclose(f);

}