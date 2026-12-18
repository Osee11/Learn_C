#ifndef MONITOR_H
#define MONITOR_H
#include <stdio.h>

/*
void afficher_cpu()      → lit /proc/cpuinfo
void afficher_mem()      → lit /proc/meminfo
void afficher_load()     → lit /proc/loadavg
void afficher_uptime()   → lit /proc/uptime
void lancer_monitor()    → boucle : clear + affiche tout + sleep(1)
*/
typedef struct loadtime{
    int heure;
    int min;
    int sec;
}loadtime;
loadtime calculer_time(float f);//calcule float en heure,min,sec
void afficher_cpu();// → lit /proc/cpuinfo
void afficher_mem();//→ lit /proc/meminfo
void afficher_load();//→ lit /proc/loadavg
void afficher_uptime();//→ lit /proc/uptime
void lancer_monitor();//→ boucle : clear + affiche tout + sleep(1)
FILE *file(char *chemin,char *mode);

#endif