#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void* tache(void *arg){
    int n = *(int *)arg;
    for(int i = 1;i<5;i++){
        printf("Thread %d\nTour numero %d\n",n,i);
        sleep(1);
    }
    return NULL;
}

int main(){
    pthread_t thread[3];
    int nombre[] = {1,2,3};
    for(int i = 0;i<3;i++){
        pthread_create(&thread[i],NULL,tache,&nombre[i]);
    }

    for (int i = 0; i < 5; i++)
    {
        /* code */
        printf("Thread depuis le main\n");
        sleep(1);
    }

    for (int i = 0; i < 3; i++)
    {
        /* code */
        pthread_join(thread[i],NULL);
    }
    
    
    


}