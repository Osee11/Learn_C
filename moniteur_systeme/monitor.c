#include "monitor.h"
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

/*
void afficher_cpu()      → lit /proc/cpuinfo
void afficher_mem()      → lit /proc/meminfo
void afficher_load()     → lit /proc/loadavg
void afficher_uptime()   → lit /proc/uptime
void lancer_monitor()    → boucle : clear + affiche tout + sleep(1)
loadtime *calculer_time(float f)
*/

/*
//loadavg(1,5,15)min,uptime(temps_ecoulee_syst_actif,temps_ecoulee_syst_inactif)secondes(en float),
    //cpuinfo(model name,cpu MHz),meminfo(MemTotal,MemAvailable,MemFree)
*/

FILE *file(char *chemin,char *mode){
    FILE *f = fopen(chemin,mode);
    if(f == NULL){
        return NULL;
    }else{
        return f;
    }
}
loadtime calculer_time(float f){
    loadtime l;
    l.heure = f/3600;
    l.min = ((int)f % 3600)/60;
    l.sec = ((int)f%60);
    return l;
}
void afficher_cpu(){
    FILE *cpuinfo = file("/proc/cpuinfo","r");
    if(cpuinfo == NULL){
        perror("Cpuinfo");
        return;
    }
    char ligne[200] = {0};
    int i = 0;
    printf("==CPUINFO==\n");
    while (fgets(ligne,sizeof(ligne),cpuinfo) != NULL){
        if(strncmp("model name",ligne,10) == 0 || strncmp("cpu MHz",ligne,7) == 0 ){
            printf("%s\n",ligne);
            i++;
        }
        if(i == 2)break;
    }
    fclose(cpuinfo);
    

}
void afficher_mem(){
    FILE *meminfo = file("/proc/meminfo","r");
    if(meminfo == NULL){
        perror("Meminfo");
        return;
    }
    char ligne[200] = {0};
    char retour[100] = {0};
    printf("==MEMINFO==\n");
    //strncat(ligne,"\n==MEMINFO==\n",(sizeof(ligne)-strlen(ligne))-1);
    while(fgets(retour,sizeof(retour),meminfo) != NULL){
        if(strstr(retour,"MemTotal") ||strstr(retour,"MemAvailable") || strstr(retour,"MemFree")){
            //printf("%s\n",ligne);
            strncat(ligne,retour,(sizeof(ligne)-strlen(ligne))-1);
        }
    }
    fclose(meminfo);
    printf("%s\n",ligne);
    return;
}    
void afficher_load(){
    //loadavg(1,5,15)
    FILE *loadavg = file("/proc/loadavg","r");
    if(loadavg == NULL){
        perror("loadavg");
        return;
    }
    float t1,t2,t3;
    fscanf(loadavg,"%f %f %f",&t1,&t2,&t3);
    printf("==LOADAVG==\nPUISSANCE CPU il y a:\n1 min: %.2f\n5 min: %.2f\n15 min: %.2f\n",t1,t2,t3);
    fclose(loadavg);
} 
void afficher_uptime(){
    FILE *uptime = file("/proc/uptime","r");
    if(uptime == NULL){
        perror("Uptime");
        return;
    }
    float t1,t2;
    fscanf(uptime,"%f %f",&t1,&t2);
        loadtime l1 = calculer_time(t1);
        loadtime l2 = calculer_time(t2);
        printf("==UPTIME==\nTEMPS ECOULE SYSTEME ACTIF: %d:%d:%d\nTEMPS ECOULE SYSTEME INACTIF: %d:%d:%d\n",l1.heure,l1.min,l1.sec,l2.heure,l2.min,l2.sec);
        fclose(uptime);
}


void lancer_monitor(){
    while(1){
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
        afficher_cpu();
        afficher_mem();
        afficher_load();
        afficher_uptime();
        sleep(5);
    }
}