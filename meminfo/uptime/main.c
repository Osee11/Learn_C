#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct MakerTime{
    int heure;
    int min;
    int sec;
}MakerTime;

void afficher(MakerTime *m){
    if(m == NULL){
        printf("Lecture impossible");
        return;
    }
        printf("%i h:%i min:%i s\n",m->heure,m->min,m->sec);
}
int main(){
    FILE *f = fopen("/proc/uptime","r");
    if(f == NULL){
        perror("Erreur");
        return -1;
    }
    
    float l1,l2;
    fscanf(f,"%f %f",&l1,&l2);
    fclose(f);
    
    MakerTime lign;
    
    lign.heure = l1 / 3600;
    lign.min = ((int)l1 % 3600) / 60;
    lign.sec = ((int)l1 % 60);

    MakerTime lign2;

    lign2.heure = l2 / 3600;
    lign2.min = ((int)l2 % 3600) / 60;
    lign2.sec = ((int)l2 % 60);

    afficher(&lign);
    afficher(&lign2);
    


}
/*
Rappel très rapide : /proc/uptime renvoie deux nombres (des flottants).

Le premier nombre : C'est le temps total écoulé depuis que le système a démarré (en secondes).

Le deuxième nombre : C'est le temps total pendant lequel le système était inactif (idle), c'est-à-dire sans rien faire de significatif (en secondes).

Les deux sont en secondes, ce qui permet de faire des calculs :

L'âge de ta machine : premier_nombre / 3600 (pour l'avoir en heures).

Le temps effectivement utilisé : premier_nombre - deuxième_nombre.


*/
/*
char *endptr;
    char ligne[10] = {0};
    char ligne2[10] = {0};


    printf("%s et %s\n",ligne,ligne2);
    float l1 = strtof(ligne,&endptr);
    if(endptr == ligne){
        printf("Erreur\n");
        return -1;
    }
    if(*endptr != '\0' && *endptr != '\n' && *endptr != ' '){
        printf("Conversion echouee\n");
        return -1;
    }
    char *endptr2;
    float l2 = strtof(ligne2,&endptr2);
    if(endptr2 == ligne2){
        printf("Erreur\n");
        return -1;
    }
    if(*endptr2 != '\0' && *endptr2 != '\n' && *endptr2 != ' '){
        printf("Conversion echouee\n");
        return -1;
    }

*/