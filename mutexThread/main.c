#include <stdio.h>
#include <pthread.h>

#define NB_THREADS 3
#define NB_TOURS   4

int compteur = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *incrementer(void *arg) {
    for (int i = 0; i < NB_TOURS; i++) {
        // TODO : verrouiller le mutex
        pthread_mutex_lock(&mutex);
        compteur++;
        
        // TODO : déverrouiller le mutex
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t threads[NB_THREADS];

    // TODO : créer les NB_THREADS threads (chacun exécute `incrementer`)
    for(int i = 0;i< NB_THREADS;i++){
        pthread_create(&threads[i],NULL,incrementer,NULL);
    }

    // TODO : attendre la fin de tous les threads (pthread_join)
    for(int i = 0;i<NB_THREADS;i++){
        pthread_join(threads[i],NULL);
    }

    printf("Résultat final : %d\n", compteur);
    printf("Attendu        : %d\n", NB_THREADS * NB_TOURS);

    return 0;
}