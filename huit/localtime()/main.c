#include <stdio.h>
#include <time.h>
#include <unistd.h>

/*
struct tm {
    int tm_sec;    // Secondes (0-59)
    int tm_min;    // Minutes (0-59)
    int tm_hour;   // Heures (0-23)
    int tm_mday;   // Jour du mois (1-31)
    int tm_mon;    // Mois (0-11) ⚠️ 0=Janvier
    int tm_year;   // Années depuis 1900 ⚠️
    int tm_wday;   // Jour de la semaine (0-6, 0=Dimanche)
    int tm_yday;   // Jour de l'année (0-365)
    int tm_isdst;  // Heure d'été ? (>0=oui, 0=non, <0=inconnu)
};
*/
/*
gcc main.c -o m
./m
*/
/*
localtime : Convertir le temps brut en heure locale décomposée
Rôle : Elle fait exactement l'inverse de mktime. Elle prend un temps brut time_t (souvent obtenu via la fonction time) et le décompose dans une structure struct tm (heures, minutes, secondes, jour, mois...), en appliquant le fuseau horaire de votre machine et le passage à l'heure d'été/hiver si nécessaire.

Attention : Tout comme gmtime, elle renvoie un pointeur vers une zone mémoire statique partagée. Si vous l'appelez deux fois de suite, le deuxième appel écrasera les données du premier. Si vous devez conserver les données, il faut copier le contenu de la structure.

Utilisation : Indispensable lorsque vous voulez extraire un élément précis de l'heure actuelle de votre machine (par exemple, afficher uniquement la minute actuelle : structure_temps->tm_min).
*/
int main(){
    time_t t = time(NULL);
    struct tm *lcl = localtime(&t);
    printf("Date d'aujourd'hui : %.02d/%.02d/%.02d\n",
        lcl->tm_mday,lcl->tm_mon+1,lcl->tm_year+1900);//%.02d/%.02d/%.02d , 0 inutile ici %.02d
    
    char *jour[] = {"Dimanche","Lundi","Mardi","Mercredi","Jeudi","Vendredi","Samedi"};
    char *mois[] = {"Janvier","Fevrier","Mars","Avril","Mai","Juin","Juillet","Aout","Septembre",
    "Octobre","Novembre","Decembre"};

    printf("Date : %s %.02d %s %.02d\n",jour[lcl->tm_wday],lcl->tm_mday,
        mois[lcl->tm_mon],lcl->tm_year+1900);
}