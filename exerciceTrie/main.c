#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Chanson{
    char *titre;
    struct Chanson *next;
}Chanson;

typedef struct Playlist{
    char *nom;
    Chanson *head;
}Playlist;
   
Chanson *creerChanson(char *titre){
    Chanson *son = malloc(sizeof(Chanson));
    son->titre = titre;
    son->next = NULL;

    return son;
}
Playlist *creerPlaylist(char *nom){
    Playlist *p = malloc(sizeof(Playlist));
    p->nom = nom;
    p->head = NULL;
    return p;
}
void libererPlaylist(Playlist *p){
    if(p == NULL) return;
    Chanson *head = p->head;
    while(head != NULL){
        Chanson *next = head->next;
        free(head);
        head = next;
    }
    free(p);
}
void trierPlaylistParTitre(Playlist *p){
    if(p == NULL || p->head == NULL || p->head->next == NULL) return;

    Chanson *dejatrier = p->head;
    Chanson *ListeNonTrier = p->head->next;
    dejatrier->next = NULL;

    while(ListeNonTrier != NULL){
        Chanson *elementSuivantNonTrier = ListeNonTrier->next;
        if(strcmp(ListeNonTrier->titre,dejatrier->titre) < 0){
            ListeNonTrier->next = dejatrier;
            dejatrier = ListeNonTrier;
        }else{
            Chanson *actuelDejaTrier = dejatrier;
            while(actuelDejaTrier->next != NULL && 
            strcmp(ListeNonTrier->titre,actuelDejaTrier->next->titre) > 0){
                actuelDejaTrier = actuelDejaTrier->next;
            }
            ListeNonTrier->next = actuelDejaTrier->next;
            actuelDejaTrier->next = ListeNonTrier;
        }
        ListeNonTrier = elementSuivantNonTrier;
    }
    p->head = dejatrier;
}
void LierChanson(Chanson *son_1,Chanson *son_2){
    if(son_1 == NULL || son_2 == NULL) return;

    son_1->next = son_2;
}

void inverserPlaylist(Playlist *p){
    if(p==NULL || p->head == NULL || p->head->next == NULL) return;
    Chanson *prev = NULL;
    Chanson *current = p->head;
    Chanson *next = NULL;

    while(current != NULL){
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    p->head = prev;
}

int main(){
    Chanson *son1 = creerChanson("jesus");
    Chanson *son2 = creerChanson("marie");
    Chanson *son3 = creerChanson("joseph");
    Chanson *son4 = creerChanson("dieu");
    Chanson *son5 = creerChanson("saintesprit");

    LierChanson(son1,son2);
    LierChanson(son2,son3);
    LierChanson(son3,son4);
    LierChanson(son4,son5);

    Playlist *p = creerPlaylist("Play1");

    p->head = son1;

        printf("\tNom de la playlist; %s\t\n",p->nom);
    printf("Disposition avant tries\n");
    printf("{");
    for(Chanson *son = p->head;son != NULL;son = son->next){
        printf("%s",son->titre);
        if (son->next != NULL)
        {
            printf(",");
        }
    }
    printf("}\n\n");
    trierPlaylistParTitre(p);
    printf("Disposition apres tries\n");
    printf("{");
    for(Chanson *son = p->head;son != NULL;son = son->next){
        printf("%s",son->titre);
        if (son->next != NULL)
        {
            printf(",");
        }
    }
    printf("}\n\n");
    inverserPlaylist(p);
    printf("PlayList apres inversion :\n");
    for(Chanson *son = p->head;son != NULL;son = son->next){
        printf("%s",son->titre);
        if(son->next != NULL){
            printf(",");
        }
    }
    printf("\n");
    libererPlaylist(p);

    printf("Appuyez sur Entrez pour quitter\n");
    getchar();

    return 0;
    }
    

    
    /*
    gcc main.c -o m
    ./m
    */
