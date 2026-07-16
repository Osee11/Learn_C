/*
🧵 Threads — Introduction

🧠 C'est quoi un thread ?
Jusqu'ici tes programmes font une chose à la fois :
main() :
    étape 1 → termine
    étape 2 → termine
    étape 3 → termine
Avec les threads, plusieurs choses en même temps :
thread 1 → télécharger
thread 2 → afficher progression    ← en parallèle !
thread 3 → écouter clavier

🏗️ La librairie — pthread
En C on utilise POSIX Threads :
c#include <pthread.h>

// Compiler avec :
gcc programme.c -o programme -lpthread

🛠️ Les fonctions essentielles
c// Créer un thread
pthread_create(&thread, NULL, fonction, argument);

// Attendre qu'un thread termine
pthread_join(thread, NULL);

// Protéger une ressource partagée
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_lock(&mutex);    // verrouiller
pthread_mutex_unlock(&mutex);  // déverrouiller

*/
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Fonction exécutée par chaque thread
void *tache(void *arg) {
    /* TODO */
    for(int i = 1;i <10;i++){
        if((80 % i) != 0 ){
            printf("%d- Bonjour\n",i);
            sleep(1);
        }else{
            printf("%d- Bonsoir\n",i);
            sleep(1);
        }
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2, thread3;

    // Créer 3 threads
    /* TODO */
    pthread_create(&thread1,NULL,tache,NULL);
    pthread_create(&thread2,NULL,tache,NULL);
    pthread_create(&thread3,NULL,tache,NULL);

    for (int i = 0; i < 7; i++)
    {
        /* code */
        printf("Printf depuis le main\n");
        sleep(1);
    }
    pthread_join(thread1,NULL);
    pthread_join(thread2,NULL);
    pthread_join(thread3,NULL);

    // Attendre que tous terminent
    /* TODO */

    return 0;
}
/*


💡 La règle clé
c// La fonction d'un thread doit toujours :
void *ma_fonction(void *arg) {
    // void *arg → argument qu'on lui passe
    // on cast selon ce qu'on attend :
    int *n = (int *)arg;

    // ... faire quelque chose ...

    return NULL;  // toujours retourner void *
}

Exemple simple à coder
3 threads qui s'exécutent en parallèle :
Thread 1 → affiche "Thread 1 : compteur 1, 2, 3..."
Thread 2 → affiche "Thread 2 : compteur 1, 2, 3..."
Thread 3 → affiche "Thread 3 : compteur 1, 2, 3..."
*/