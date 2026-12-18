#include <stdio.h>


/*typedef struct loadavg{
    int un_min,cinq_min,quinze_min;
}loadavg;*/
int main(){
    FILE *f = fopen("/proc/loadavg","r");
    if(f == NULL){
        perror("Erreur");
        return -1;
    }
    float ch1,ch2,ch3;
    fscanf(f,"%f %f %f",&ch1,&ch2,&ch3);//%.2f au lieu de %f pour afficher 2 décimales seulement 

    printf("La charge de votre pc sur:\n");
    printf("Une minute(recemment): %f\ncinq minutes: %f\nquinze minutes: %f\n==FIN==\n",ch1,ch2,ch3);

}