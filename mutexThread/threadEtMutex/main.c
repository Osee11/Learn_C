#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
 #define NB_TOURS 5
 #define NB_THREAD 3
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int compteur = 0;
void *afficherHello(void *arg){
    int n = *(int *)arg;
    free(arg);
    for (int i = 0; i < NB_TOURS; i++)
    {
        /* code */
        pthread_mutex_lock(&mutex);
        printf("Thread %d : Tour %d | Valeur compteur %d\nHello\n",n,i,compteur);
        compteur++;
        pthread_mutex_unlock(&mutex);
    } 
    return NULL;
}

int main(){
    pthread_t thread[NB_THREAD];

    for (int i = 0; i < NB_THREAD; i++)
    {
        /* code */
        int *arg = malloc(sizeof(int));
        if(arg == NULL)return -1;
        *arg = i;
        pthread_create(&thread[i],NULL,afficherHello,arg);

        
    }

    for (int i = 0; i < 5; i++)
    {
        /* code */
        printf("Tour %d: Programme parallele au thread\n",i);
    }
    
    for (int i = 0; i < NB_THREAD; i++)
    {
        /* code */
        pthread_join(thread[i],NULL);
    }
    
    
}