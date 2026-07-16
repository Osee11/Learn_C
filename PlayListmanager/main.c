/*
 * PROJET : GESTIONNAIRE DE PLAYLIST MUSICALE
 * 
 * Compilation : gcc playlist.c -o playlist
 * Exécution : ./playlist
 * 
 * OBJECTIF : Pratiquer les listes chaînées avec un projet concret
 */
/*
 Formules de base
Heures : duree / 3600

Minutes : (duree % 3600) / 60

Secondes : duree % 60
    */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
/*
Fonctions utiles de <time.h> :
time() : obtenir le timestamp actuel

ctime() : convertir timestamp en string lisible

clock() : mesurer le temps CPU

difftime() : différence entre deux timestamps
*/
// ============================================================
// STRUCTURES
// ============================================================

#define CROISSANT 1
#define DECROISSANT 0

typedef struct Chanson {
    int id;
    char titre[100];
    char artiste[50];
    int duree;  
    struct Chanson *next;
} Chanson;

typedef struct Playlist {
    Chanson *head;
    int nb_chansons;
    char nom[50];
} Playlist;

// ============================================================
// PROTOTYPES - GESTION DE BASE
// ============================================================

/**
 * Créer une nouvelle chanson
 * Retourne un pointeur vers la chanson créée
 */
Chanson* creer_chanson(int id, const char *titre, const char *artiste, int duree);

/**
 * Initialiser une playlist vide
 */
void init_playlist(Playlist *p, const char *nom);

/**
 * Libérer toute la mémoire de la playlist
 */
void liberer_playlist(Playlist *p);

// ============================================================
// PROTOTYPES - AJOUT/SUPPRESSION
// ============================================================

/**
 * Ajouter une chanson à la fin de la playlist
 */
void ajouter_chanson_fin(Playlist *p, Chanson *chanson);

/**
 * Ajouter une chanson au début de la playlist
 */
void ajouter_chanson_debut(Playlist *p, Chanson *chanson);

/**
 * Supprimer une chanson par son ID
 * Retourne 1 si trouvée et supprimée, 0 sinon
 */
int supprimer_chanson_par_id(Playlist *p, int id);

/**
 * Supprimer une chanson par son titre
 * Retourne 1 si trouvée et supprimée, 0 sinon
 */
int supprimer_chanson_par_titre(Playlist *p, const char *titre);

/**
 * Supprimer toutes les chansons de la playlist
 */
void vider_playlist(Playlist *p);

// ============================================================
// PROTOTYPES - AFFICHAGE
// ============================================================

/**
 * Afficher toute la playlist avec un format joli
 */
void afficher_playlist(Playlist *p);

/**
 * Afficher une seule chanson
 */
void afficher_chanson(Chanson *c, int numero);

/**
 * Afficher les statistiques de la playlist
 * (nombre de chansons, durée totale, chanson la plus longue, etc.)
 */
void afficher_statistiques(Playlist *p);
int calculerHeure(int dureeEnSec);
int calculerMinute(int dureeEnSec);
int calculerSeconde(int dureeEnSec);

// ============================================================
// PROTOTYPES - RECHERCHE
// ============================================================

/**
 * Rechercher une chanson par ID
 * Retourne un pointeur vers la chanson ou NULL si non trouvée
 */
Chanson* rechercher_par_id(Playlist *p, int id);

/**
 * Rechercher une chanson par titre (exacte)
 * Retourne un pointeur vers la chanson ou NULL si non trouvée
 */
Chanson* rechercher_par_titre(Playlist *p, const char *titre);

/**
 * Rechercher toutes les chansons d'un artiste
 * Affiche les résultats
 */
void rechercher_par_artiste(Playlist *p, const char *artiste);

// ============================================================
// PROTOTYPES - TRI
// ============================================================

/**
 * Trier la playlist par titre (ordre alphabétique)
 */
void trier_par_titre(Playlist *p);

/**
 * Trier la playlist par artiste (ordre alphabétique)
 */
void trier_par_artiste(Playlist *p);

/**
 * Trier la playlist par durée (croissant ou décroissant)
 * ordre : 1 = croissant, -1 = décroissant
 */
void trier_par_duree(Playlist *p, int ordre);

// ============================================================
// PROTOTYPES - LECTURE/SHUFFLE
// ============================================================

/**
 * "Lire" la playlist (afficher chanson par chanson avec délai)
 * Simule la lecture de la playlist
 */
void charger_playlist(Playlist *p);

/**
 * Mélanger aléatoirement la playlist (shuffle)
 */
void shuffle_playlist(Playlist *p);

/**
 * Passer à la chanson suivante
 * Retourne un pointeur vers la chanson suivante
 */
Chanson* chanson_suivante(Chanson *actuelle);

/**
 * Aller à une position spécifique (index)
 * Retourne un pointeur vers la chanson à cet index ou NULL
 */
Chanson* aller_a_position(Playlist *p, int position);

// ============================================================
// PROTOTYPES - FICHIERS
// ============================================================

/**
 * Sauvegarder la playlist dans un fichier CSV
 * Format : id,titre,artiste,duree
 * Retourne 1 si succès, 0 si échec
 */
void sauvegarderPlaylist(Playlist *p);

/**
 * Charger une playlist depuis un fichier CSV
 * Retourne 1 si succès, 0 si échec
 */
//int charger_playlist(Playlist *p, const char *nom_fichier);

// ============================================================
// PROTOTYPES - FONCTIONNALITÉS AVANCÉES
// ============================================================

/**
 * Fusionner deux playlists
 * Ajoute toutes les chansons de p2 à la fin de p1
 */
void fusionner_playlists(Playlist *p1, Playlist *p2);

/**
 * Créer une copie de la playlist
 */
Playlist* copier_playlist(Playlist *p);

/**
 * Inverser l'ordre de la playlist
 */
void inverser_playlist(Playlist *p);

/**
 * Obtenir les N premières chansons (créer un "Best of")
 */
Playlist* creer_best_of(Playlist *p, int n);

/**
 * Supprimer les doublons (même titre et artiste)
 */
void supprimer_doublons(Playlist *p);

// ============================================================
// PROTOTYPES - UTILITAIRES
// ============================================================

/**
 * Convertir durée en secondes vers format "MM:SS"
 */
void secondes_vers_format(int secondes, char *buffer);

/**
 * Calculer la durée totale de la playlist
 */
int calculer_duree_totale(Playlist *p);

/**
 * Trouver la chanson la plus longue
 */
Chanson* trouver_plus_longue(Playlist *p);

/**
 * Trouver la chanson la plus courte
 */
Chanson* trouver_plus_courte(Playlist *p);

/**
 * Compter le nombre de chansons d'un artiste
 */
int compter_par_artiste(Playlist *p, const char *artiste);

/**
 * Générer un ID unique pour une nouvelle chanson
 */
int generer_id_unique(Playlist *p);

// ============================================================
// PROTOTYPES - INTERFACE UTILISATEUR
// ============================================================

/**
 * Afficher le menu principal
 */
void afficher_menu();

/**
 * Gérer le choix de l'utilisateur
 */
void gerer_choix(Playlist *p, int choix);

/**
 * Saisir une nouvelle chanson depuis le clavier
 */
Chanson* saisir_chanson_interactive(Playlist *p);

/**
 * Menu de tri (demander à l'utilisateur comment trier)
 */
void menu_tri(Playlist *p);

/**
 * Menu de recherche
 */
void menu_recherche(Playlist *p);

/**
 * Afficher un message de bienvenue stylé
 */
void afficher_bienvenue();

/**
 * Pause (attendre l'appui sur Entrée)
 */
void pause_ecran();

/**
 * Effacer l'écran (multi-plateforme)
 */
void effacer_ecran();

// ============================================================
// FONCTION PRINCIPALE
// ============================================================

int main() {
    // À TOI : Implémenter la boucle principale du programme
    // 1. Initialiser la playlist
    // 2. Afficher le menu
    // 3. Gérer les choix utilisateur
    // 4. Libérer la mémoire à la fin
    Playlist *playlist = malloc(sizeof(Playlist));
    if(playlist == NULL){
        printf("Erreur lors du lancement\n");
        return 1;
    }
    int choix;
    init_playlist(playlist,"Play1");
    afficher_bienvenue();
    do {
    effacer_ecran();
    afficher_menu();
    scanf("%d",&choix);
    gerer_choix(playlist,choix);
    pause_ecran();
} while(choix != 0);

liberer_playlist(playlist);
free(playlist);
    
    return 0;
}

// ============================================================
// IMPLÉMENTATIONS - À COMPLÉTER PAR TOI !
// ============================================================

Chanson* creer_chanson(int id, const char *titre, const char *artiste, int duree) {
    // À COMPLÉTER
    Chanson *chanson = malloc(sizeof(Chanson));
    if (chanson == NULL)
    {
        /* code */
        printf("Erreur d'allocation\n");
        return NULL;
    }
    chanson->id = id;
    strcpy(chanson->titre,titre);
    strcpy(chanson->artiste, artiste);
    chanson->duree = duree;
    chanson->next = NULL;
    return chanson;
}

void init_playlist(Playlist *p, const char *nom) {
    // À COMPLÉTER
    p->head = NULL;
    p->nb_chansons = 0;
    strcpy(p->nom,nom);
}

void liberer_playlist(Playlist *p) {
    // À COMPLÉTER
    //free(p->head);
    vider_playlist(p);
}

void ajouter_chanson_fin(Playlist *p, Chanson *chanson) {
    // À COMPLÉTER
    if (p->head == NULL)
    {
       p->head = chanson;
       p->nb_chansons++;
    }else{
        Chanson *nouveau = p->head;
        while (nouveau->next != NULL)
        {
            nouveau = nouveau->next;
        }
        nouveau->next = chanson;
        p->nb_chansons++;
        
    }
}

void ajouter_chanson_debut(Playlist *p, Chanson *chanson) {
    // À COMPLÉTER
    if (p->head == NULL)
    {
        p->head = chanson;
        p->nb_chansons++;
    }else{
        Chanson *head = p->head;
        Chanson *nouveau = chanson;
        nouveau->next = head;
        p->head = nouveau;
        p->nb_chansons++;

    }
    
}

int supprimer_chanson_par_id(Playlist *p, int id) {
    // À COMPLÉTER
    Chanson *prev = NULL;
    Chanson *current = p->head;
    if (p != NULL)
    {
        if (current != NULL)
        {
            if (current->id == id)
                {
                    Chanson *head = current->next;
                    free(current);
                    p->head = head;
                    p->nb_chansons --;
                    return 1;
                }
                else{
                prev = current;
                current = current->next;
                    while (current != NULL)
            {
                if (current->id == id)
                {
                    prev->next = current->next;
                    free(current);
                    p->nb_chansons --;
                    return 1;
                }
                prev = current;
                current = current->next;
            }
                printf("Introuvable");
                return 0;
                }
        }else{
            printf("Playlist Vide.\n");
            return 0;
        }
    }else{
            printf("Playslist inexistant.\n");
            return 0;
        }
}

int supprimer_chanson_par_titre(Playlist *p, const char *titre) {
    // À COMPLÉTER
    Chanson *prev = NULL;
    Chanson *current = p->head;

    if (p != NULL)
    {
        if (current != NULL)
        {
        if (strcmp(current->titre,titre) == 0)
    {
        p->head= current->next;
        free(current);
        p->nb_chansons--;
        return 1;
    }else{
        prev = current;
        current = current->next;

        while (current != NULL)
        {
            if (strcmp(current->titre,titre) == 0)
            {
                prev->next = current->next;
                free(current);
                p->nb_chansons--;
                return 1;
            }
            prev = current;
            current = current->next;
        }
        printf("Introuvable.\n");
        return 0;
        
    }
        }else{
            printf("Playlist vide...\n");
            return 0;
        }
        
    }else{
        printf("Playlist inexistant...\n");
        return 0;
    }
}

void vider_playlist(Playlist *p) {
    // À COMPLÉTER
    if (p != NULL)
    {
        Chanson *chanson = p->head;
        if (chanson != NULL)
        {
        while (chanson != NULL)
        {
            Chanson *suivant = chanson->next;
            free(chanson);
            chanson = suivant;
        }
        p->nb_chansons = 0;
        p->head = NULL;
        printf("succes...\n");
        return;
        }else{
            //printf("Playlist deja vide...\n");
            return;
        }
    }
    
}

void afficher_playlist(Playlist *p) {
    // À COMPLÉTER
    if (p != NULL)
    {
        Chanson *tete = p->head;
        
        
        printf("Playlist: %s\n",p->nom);
        printf("Nombres de chanson (s): %i\n",p->nb_chansons);
        if (tete != NULL)
        {
            printf("Liste des sons :\n");
            int i = 0;
            while (tete != NULL)
            {
              afficher_chanson(tete,i+1);
              tete = tete->next;
              i++;
            }
        }else{
            printf("Liste des sons(vide)...\n");
            return;
        }
        
    }
    
}

void afficher_chanson(Chanson *c, int numero) {
    // À COMPLÉTER
        printf("Numero:%d.[ID-%d]-Titre: %s -Artiste: %s -Duree: %d\n",numero,c->id,c->titre,c->artiste,c->duree);   
}

void afficher_statistiques(Playlist *p) {
    // À COMPLÉTER
    if (p == NULL || p->head == NULL) return;
Chanson *longue = p->head;
Chanson *courte = p->head;
char artiste[100][100];
int freq[100] = {0};
int nbrChanson = 0;
int nbrArtiste = 0;
int dureeTotal =0;
    Chanson *son = p->head;

   /*int heure = dureeTo / 3600;
   int min = (dureeTo % 3600) / 60;
   dureeMo = dureeTo / count;
   int heureMoy = dureeMo / 3600;
   int minMoyenne = (dureeMo % 3600) / 60;
   int secMoyenne = dureeMo % 60;*/

   for(Chanson *ch = p->head;ch != NULL;ch = ch->next){
    dureeTotal +=ch->duree;

    /*if(ch->duree > longue->duree){longue->duree = ch->duree;}
    if(ch->duree < courte->duree){courte->duree = ch->duree;}*/

    if(ch->duree > longue->duree){longue = ch;}
    if(ch->duree < courte->duree){courte = ch;}
    nbrChanson++;
    
    int found = -1;
    for(int i = 0;i<nbrArtiste;i++){
        if(strcmp(artiste[i],ch->artiste) == 0){
            found = i;
        }
    }
    if(found == -1){
        strcpy(artiste[nbrArtiste],ch->artiste);
        freq[nbrArtiste] = 1;
        nbrArtiste++;
    }else{
        freq[found]++;
    }

   }
   int dureeMoyenne = dureeTotal / nbrChanson;

   int maxFreq = 0; int idxMax = 0; 
   for (int i = 0; i < nbrArtiste; i++) 
   { if (freq[i] > maxFreq) { maxFreq = freq[i]; idxMax = i; } }

   

    printf("\t=== STATISTIQUES Playlist %s ===\t\n",p->nom);
printf("• Durée totale : %.02dh %.02dmin (%d secondes)\n",
    calculerHeure(dureeTotal),calculerMinute(dureeTotal),dureeTotal);
printf("• Durée moyenne : %.02dh %.02dmin %.02dsec (%d secondes)\n",
    calculerHeure(dureeMoyenne),calculerMinute(dureeMoyenne),calculerSeconde(dureeMoyenne),
    dureeMoyenne);
printf("• Chanson la plus longue : \"%s\" (%.02dmin %.02dsec)\n",
    longue->titre,calculerMinute(longue->duree),
calculerSeconde(longue->duree));
printf("• Chanson la plus courte : \"%s\" (%.02dmin %.02dsec)\n",
    courte->titre,calculerMinute(courte->duree),
calculerSeconde(courte->duree));
printf("• Nombre d'artistes différents : %d\n",nbrArtiste);
printf("• Artiste le plus présent : %s (%d chansons)\n",
    artiste[idxMax],maxFreq);
/*
• Artiste le plus présent : Daft Punk (4 chansons)
    */
}

int calculerHeure(int dureeEnSec){
    return dureeEnSec / 3600;
}
int calculerMinute(int dureeEnSec){
    return (dureeEnSec % 3600) / 60;
}
int calculerSeconde(int dureeEnSec){
    return dureeEnSec % 60;
}

Chanson* rechercher_par_id(Playlist *p, int id) {
    // À COMPLÉTER
    if(p == NULL || p->head == NULL) return NULL;

    for(Chanson *son = p->head;son != NULL;son = son->next){
        if(son->id == id){return son;}
    }
    return NULL;
}

Chanson* rechercher_par_titre(Playlist *p, const char *titre) {
    // À COMPLÉTER
    if(p == NULL || p->head == NULL) return NULL;
    for(Chanson *son = p->head;son != NULL;son = son->next){
        if(strcmp(son->titre,titre) == 0){
            return son;
        }
        
    }
    return NULL;
}

void rechercher_par_artiste(Playlist *p, const char *artiste) {
    // À COMPLÉTER
    int count = 0;
    if(p == NULL || p->head == NULL) return;
    for(Chanson *son = p->head;son != NULL;son = son->next){
        if(strcmp(son->artiste,artiste) == 0){
            afficher_chanson(son,son->id);
            count++;
            //printf("Trouvé\n");
        }
    }
    if(count == 0){
        printf("Aucun resultat\n");
    }
    
}

void trier_par_titre(Playlist *p) {
    // À COMPLÉTER (DIFFICILE : tri de liste chaînée)
    if(p == NULL || p->head == NULL || p->head->next == NULL) return;
    Chanson *listeTrier = p->head;
    Chanson *TetelisteNonTrier = p->head->next;
    listeTrier->next = NULL;

    while(TetelisteNonTrier != NULL){
        Chanson *suivant = TetelisteNonTrier->next;
        if(strcmp(TetelisteNonTrier->titre,listeTrier->titre) < 0){
            TetelisteNonTrier->next = listeTrier;
            listeTrier = TetelisteNonTrier;
        }else{
            Chanson *noeudActuelTrier = listeTrier;
            while(noeudActuelTrier->next != NULL && 
            strcmp(TetelisteNonTrier->titre,noeudActuelTrier->next->titre) > 0){
                noeudActuelTrier = noeudActuelTrier->next;
            }
            TetelisteNonTrier->next = noeudActuelTrier->next;
            noeudActuelTrier->next = TetelisteNonTrier;
        }
        TetelisteNonTrier = suivant;
    }
    p->head = listeTrier;
}

void trier_par_artiste(Playlist *p) {
    // À COMPLÉTER
    if(p == NULL || p->head == NULL || p->head->next == NULL) return;

    Chanson *trierDeja = p->head;
    Chanson *NonTrier = p->head->next;
    trierDeja->next = NULL;

    while(NonTrier != NULL){
        Chanson *SuivantAtrier = NonTrier->next;
        if(strcmp(NonTrier->artiste,trierDeja->artiste) < 0){
            NonTrier->next = trierDeja;
            trierDeja = NonTrier;
        }else{
            Chanson *courantDejaTrier = trierDeja;
            while(courantDejaTrier->next != NULL && strcmp(NonTrier->artiste,courantDejaTrier->next->artiste) > 0){
                courantDejaTrier = courantDejaTrier->next;
            }
            NonTrier->next = courantDejaTrier->next;
            courantDejaTrier->next = NonTrier;
        }
        NonTrier = SuivantAtrier;
    }
    p->head = trierDeja;
}

void trier_par_duree(Playlist *p, int ordre) {
    // À COMPLÉTER
    if(p == NULL || p->head == NULL || p->head->next == NULL) return;
    Chanson *dejaTrier = p->head;
    Chanson *nontrier = p->head->next;
    dejaTrier->next = NULL;
    while(nontrier != NULL){
        Chanson *suivant = nontrier->next;
        int comparer = (ordre == 1) ? (nontrier->duree < dejaTrier->duree) :
         (nontrier->duree > dejaTrier->duree);
        if(comparer){
            nontrier->next = dejaTrier;
            dejaTrier = nontrier;
        }else{
            Chanson *courant = dejaTrier;
            while (courant->next != NULL &&
                ((ordre == 1 && nontrier->duree > courant->next->duree) ||
                (ordre != 1 && nontrier->duree < courant->next->duree))) {
                courant = courant->next;
                }
        nontrier->next = courant->next;
        courant->next = nontrier;
        }
        nontrier = suivant;
    }
        p->head = dejaTrier;
}

void sauvegarderPlaylist(Playlist *p){
    if(p==NULL) return;
    char filename[100];
    snprintf(filename,sizeof(filename),"%s.playlist",p->nom);
    FILE *create = fopen(filename,"w");
    if(create == NULL){
        printf("Echec de creation de %s\n",filename);
        return;
    }
    Chanson *courant = p->head;
    while(courant != NULL){
        if(fprintf(create,"%d|%s|%s|%d\n",courant->id,courant->titre,courant->artiste,courant->duree) < 0){
            printf("Erreur lors de l'ecriture dans le fichier %s\n",filename);
            fclose(create);
            remove(filename);
            return;
        }
        courant = courant->next;
    }
    fclose(create);
}

void charger_playlist(Playlist *p) {
    // À COMPLÉTER
    if(p != NULL) vider_playlist(p);
    char filename[100];
    snprintf(filename,sizeof(filename),"%s.playlist",p->nom);
    FILE *ouvrir = fopen(filename,"r");
    if(ouvrir == NULL){printf("Erreur\n"); return;}
    char artiste[50],titre[50];
    int id,duree;
    
    char ligne[300];
    while(fgets(ligne,sizeof(ligne),ouvrir)){
         if (sscanf(ligne,"%d|%49[^|]|%49[^|]|%d",&id,titre,artiste,&duree)== 4) {
            Chanson *son = creer_chanson(id,titre,artiste,duree);
            ajouter_chanson_fin(p,son);
            
         }
    }
    fclose(ouvrir);
}

void shuffle_playlist(Playlist *p) {
    // À COMPLÉTER (DIFFICILE : mélange aléatoire)
    if(p == NULL || p->head == NULL || p->head->next == NULL) return;
    int taille = p->nb_chansons;
    Chanson **tableau = malloc(taille * sizeof(Chanson*));
    if(tableau == NULL){printf("Erreur\n");}
    Chanson *courant = p->head;
    for(int i = 0;i<taille;i++){
        tableau[i] = courant;
        courant = courant->next;
    }
    srand(time(NULL));
    for(int i =taille - 1;i > 0;i--){
        int j = rand() % (i+1);
        Chanson *temp = tableau[i];
        tableau[i] = tableau[j];
        tableau[j] = temp;
    }

    //vider_playlist(p);
    Chanson *head = tableau[0];
    for(int i =0;i < taille-1;i++){
        tableau[i]->next = tableau[i+1];
    }
    tableau[taille-1]->next = NULL;
    
    p->head = tableau[0];
    free(tableau);
    return;
    
}

Chanson* chanson_suivante(Chanson *actuelle) {
    // À COMPLÉTER
    if(actuelle == NULL|| actuelle->next == NULL) return NULL;
    return actuelle->next;
}

Chanson* aller_a_position(Playlist *p, int position) {
    // À COMPLÉTER
    if(p == NULL ||p->head == NULL|| position < 0) return NULL;
    Chanson *courant = p->head;
    int pos = 1;
    while(courant != NULL){
        if(pos == position){
            return courant;
        }
        courant = courant->next;
        pos++;
    }
    return NULL;
}

void fusionner_playlists(Playlist *p1, Playlist *p2) {
    // À COMPLÉTER
    if(p1 == NULL || p2 == NULL) return;
     if(p2->head == NULL) return;
     if(p1->head == NULL){
        p1->head = p2->head;
        p1->nb_chansons = p2->nb_chansons;
        p2->head = NULL;
        p2->nb_chansons = 0;
        return;
     }
        Chanson *courant = p1->head;
            while(courant->next != NULL){
            courant = courant->next;
            }
    courant->next = p2->head;
    p1->nb_chansons +=p2->nb_chansons;
    p2->head = NULL;
    p2->nb_chansons = 0;
}
    

    

Playlist* copier_playlist(Playlist *p) {
    // À COMPLÉTER
    if(p == NULL) return NULL;
    Playlist *copyDeP = malloc(sizeof(Playlist));
    if(copyDeP == NULL){printf("Erreur d'allocation;\n"); return NULL;}
    init_playlist(copyDeP,p->nom);
    
    Chanson *courant = p->head;
    while (courant != NULL)
    {
        Chanson *nouveau = creer_chanson(courant->id,courant->titre,courant->artiste,courant->duree);
        ajouter_chanson_fin(copyDeP,nouveau);
        courant = courant->next;
    }

    return copyDeP;
}

void inverser_playlist(Playlist *p) {
    // À COMPLÉTER (Tu as déjà fait ça dans les exercices !)
    if(p == NULL||p->head == NULL || p->head->next == NULL) return;

    Chanson *prev = NULL;
    Chanson *current = p->head;
    Chanson *next = NULL;

    while (current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    p->head = prev;
    
}

Playlist* creer_best_of(Playlist *p, int n) {
    // À COMPLÉTER
    if(p==NULL || p->head == NULL || n <= 0) return NULL;
    Playlist *play = malloc(sizeof(Playlist));
    if(play == NULL){printf("Erreur\n"); return NULL;}
    char nomPlay[100];
    snprintf(nomPlay,sizeof(nomPlay),"BestOf_%s",p->nom);
    init_playlist(play,nomPlay);
    Chanson *courant = p->head;
    int compteur = 0;
    while(courant != NULL && compteur < n){
        //if(compteur == n  ) break;
        
            Chanson *copy = creer_chanson(courant->id,courant->titre,courant->artiste,courant->duree);
           ajouter_chanson_fin(play,copy);
           compteur++;
           courant = courant->next;
        

    }
    return play;
}

void supprimer_doublons(Playlist *p) {
    // À COMPLÉTER (DIFFICILE)
    if(p == NULL || p->head == NULL || p->head->next == NULL) return;

    Chanson *son = p->head;
    //Chanson *next = son->next;
    while (son != NULL)
    {
        Chanson *c = son->next;
        Chanson *prev = son;

            while(c != NULL){
                    if(strcmp(c->artiste,son->artiste) == 0 && strcmp(c->titre,son->titre) == 0){
                        prev->next = c->next;
                        free(c);
                        c = prev->next;
                        p->nb_chansons--;
                    }else{
                        prev = c;
                        c = c->next;
                    }
        }
        son = son->next;
    }
    
    
}

void secondes_vers_format(int secondes, char *buffer) {
    // À COMPLÉTER
    // Exemple : 245 secondes → "4:05"
    int min = calculerMinute(secondes);
    int sec = calculerSeconde(secondes);
    sprintf(buffer, "%d:%02d", min, sec);

}

int calculer_duree_totale(Playlist *p) {
    if(p==NULL || p->head == NULL) return 0;
    int dureeEnSec = 0;
    for(Chanson *son = p->head;son != NULL;son = son->next){
        dureeEnSec+=son->duree;
    }
    return dureeEnSec;

}

Chanson* trouver_plus_longue(Playlist *p) {
    // À COMPLÉTER
    if(p==NULL || p->head == NULL) return NULL;
    Chanson *courant = p->head;
    Chanson *sonLong = p->head;
    int SonPlusLong = courant->duree;
    while(courant != NULL){
        if(SonPlusLong < courant->duree){
            SonPlusLong = courant->duree;
            sonLong = courant;
        }
        courant = courant->next;
    }
    return sonLong;
}

Chanson* trouver_plus_courte(Playlist *p) {
    // À COMPLÉTER
    if(p==NULL || p->head == NULL) return NULL;
    Chanson *courant = p->head;
    Chanson *sonCourte = p->head;
    int dureeCourte = courant->duree;
    while(courant != NULL){
        if(dureeCourte > courant->duree){
            dureeCourte = courant->duree;
            sonCourte = courant;
        }
        courant = courant->next;
        
    }
    return sonCourte;
}

int compter_par_artiste(Playlist *p, const char *artiste) {
    // À COMPLÉTER
    if(p==NULL || p->head == NULL) return 0;
    Chanson *courant = p->head;
    int count = 0;

    while(courant != NULL){
        if(strcmp(courant->artiste,artiste) == 0){
            count++;
        }
        courant = courant->next;
    }
    return count;
}

int generer_id_unique(Playlist *p) {
    // À COMPLÉTER
    // Astuce : parcourir et trouver le max ID + 1
    if(p == NULL || p->head == NULL ) return 1;
    Chanson *courant = p->head;
    int id = p->head->id;
    
    
        while(courant != NULL){
            if(courant->id > id){
                id = courant->id;
            }
            courant = courant->next;
        }
        return id+1;
    }


void afficher_menu() {
    // À COMPLÉTER
    printf("\n=== MENU PRINCIPAL ===\n");
    printf("1. Ajouter une chanson\n");
    printf("2. Supprimer une chanson\n");
    printf("3. Afficher la playlist\n");
    printf("4. Lire une chanson\n");
    printf("5. Inverser la playlist\n");
    printf("6. Mélanger la playlist (shuffle)\n");
    printf("7. Créer un Best Of (n premières chansons)\n");
    printf("8. Fusionner deux playlists\n");
    printf("9. Supprimer les doublons\n");
    printf("10. Trouver la chanson la plus longue\n");
    printf("11. Trouver la chanson la plus courte\n");
    printf("12. Compter les chansons d’un artiste\n");
    printf("13. Afficher la durée totale de la playlist\n");
    printf("14. Ajouter une nouvelle chanson \n");
    printf("0. Quitter\n");
    printf("Choix : ");
    // ... etc
}

void gerer_choix(Playlist *p, int choix) {
    // À COMPLÉTER
    // Grand switch/case pour gérer chaque option
    switch(choix) {
        case 1: 
            // Ajouter une chanson
            char titre[100];
            char artiste[60];
            int duree;
            
            Chanson *son = saisir_chanson_interactive(p);
            if (son != NULL)
            {
                ajouter_chanson_fin(p,son);
            printf("Son creer et ajouter a la playList %s\n",p->nom);
            break;
            }
            
            
        case 2:
            // Supprimer une chanson
            int choisir;
            printf("Supprimer ce son en utilisant son :\n1-Id\n2-Titre\n");
            scanf("%d",&choisir);
            if(choisir == 1){
                printf("Entrez le Id de la chanson\n");
                int id;
                scanf("%d",&id);
                supprimer_chanson_par_id(p,id);
                printf("Chanson supprimer avec succes\n");
            }else if (choisir == 2){
                char titre[100];
            printf("Entrez le titre du son\n");
            while (fgets(titre,sizeof(titre),stdin) == NULL){
                if(feof(stdin)){
                    break;
                }else{
                printf("Erreur,recommencez svp\n");
                clearerr(stdin);
                printf("Entrez le titre du son\n");
                }
            }
            titre[strcspn(titre,"\n")] = '\0';

            supprimer_chanson_par_titre(p,titre);
            printf("Son supprimee avec succes");
            
            }else{
                printf("Erreur\n");
            }
            break;
        case 3:
            // Afficher la playlist
            afficher_playlist(p);
            break;
        case 4:
            // Lire une chanson
            if(p == NULL || p->head == NULL){
                printf("Playlist vide\n");
                break;
            }else{
                 printf("Entrer la position du son dans la playlist:\n");
        int position;
        scanf("%i",&position);
        Chanson *son = aller_a_position(p,position);
        
        if(son != NULL){
            char buffer[12];
        secondes_vers_format(son->duree,buffer);

            printf("\t--- CHANSON ---\t\n");
            printf("ID :%i \n",son->id);
            printf("Titre :%s \n",son->titre);
            printf("Artiste : %s\n",son->artiste);
            printf("Durée : %s",buffer);
        }else{
            printf("Aucune chanson n'est a cette position\n");
        }
            }
            break;
        case 5:
            // Inverser la playlist
            if(p == NULL || p->head == NULL || p->head->next == NULL){
                printf("Inversion impossible\n");
                break;
            }else{
                printf("Inversion de la playList en cours ...\n");
            inverser_playlist(p);
            printf("Playlist inversé avec succes...\n");
            break;
            }
            
        case 6:
            // Mélanger la playlist (shuffle)
            if(p == NULL || p->head == NULL || p->head->next == NULL){
                printf("Melange impossible\n");
                break;
            }
                printf("Melange de la playlist en cours ...\n");
                shuffle_playlist(p);
                printf("Playlist mélangé avec succes\n");
            break;
        case 7:
            // Créer un Best Of
            if(p==NULL || p->head == NULL){
                printf("Impossible de creer un best-Of de la playlist\n");
                break;
            }
            int n;
            printf("Combien de son vous voulez copier dans la nouvelle copie de la playlist ? Nombre de son disponible :%i",p->nb_chansons);
            scanf("%i",&n);
            Playlist* play = creer_best_of(p,n);
            sauvegarderPlaylist(play);
            printf("Succes...");
            break;
        case 8:
            {// Fusionner avec une autre playlist
    char nom[100];
    printf("Entrez le nom de la seconde playlist (sans extension)\n");
    scanf(" %99[^\n]", nom);  // 
    Playlist *p2 = malloc(sizeof(Playlist));
    if(p2 == NULL) {
        printf("Erreur d'allocation\n");
        break;
    }
    
    //  Donner un nom à p2 AVANT de charger
    init_playlist(p2, nom);
    
    //  Utiliser lire_playlist() pour CHARGER (même si le nom est trompeur)
    charger_playlist(p2);  // Ça va vider p2 et le remplir avec le fichier
    
    if(p2->head != NULL) {
        printf("🔄 Fusion de '%s' et '%s' en cours...\n", p->nom, p2->nom);
        fusionner_playlists(p, p2);
        printf(" Fusion réussie ! Nouveau total : %d chansons\n", p->nb_chansons);
        
        // Sauvegarder automatiquement après fusion
        sauvegarderPlaylist(p);
    } else {
        printf("Impossible de charger la playlist '%s'\n", nom);
    }
    
    free(p2);  // p2->head est NULL (lire_playlist a vidé avant de charger)
    break;}
            
        case 9:
            // Supprimer les doublons
            if(p== NULL || p->head == NULL || p->head->next == NULL){
                printf("Erreur\n");
                break;
            }
            supprimer_doublons(p);
            break;
        case 10:
        {
            // Trouver la chanson la plus longue
            if(p== NULL || p->head == NULL ){
                printf("Erreur\n");
                break;
            }
            printf("Voici la chanson la plus longue de la playlist\n");
            Chanson *sonlong = trouver_plus_longue(p);
            afficher_chanson(sonlong,sonlong->id);

            break;
        }
            
        case 11:
        {
            // Trouver la chanson la plus courte
            if(p== NULL || p->head == NULL){
                printf("Erreur\n");
                break;
            }
            printf("Voici la chanson la plus courte de la playlist\n");
            Chanson *sonCourte = trouver_plus_courte(p);
            afficher_chanson(sonCourte,sonCourte->id);

            break;
        }
            
        case 12:
        {
            // Compter les chansons d’un artiste
            if(p == NULL || p->head == NULL){
                printf("Erreur\n");
                break;
            }
            char artiste[100];
            printf("Entrez le nom de l'artiste\n");
            scanf(" %99[^\n]",artiste);
            int nbrSon = compter_par_artiste(p,artiste);

            printf("L'artiste %s a %d chansons\n",artiste,nbrSon);
            break;
        }
            
            
        case 13:
        {
            // Afficher durée totale
            if(p == NULL || p->head == NULL){
                printf("Erreur\n");
                break;
            }
            int durreetotale = calculer_duree_totale(p);
            char buffer[12];
            secondes_vers_format(durreetotale,buffer);
            printf("La duree totale de la playlist %s est de %s",p->nom,buffer);
            break;
        }
            
        case 14:
        {
            //  Ajouter une nouvelle chanson avec un nouveau ID unique
           Chanson *son = saisir_chanson_interactive(p);
           if(son != NULL){
            ajouter_chanson_fin(p,son);
            printf("Chanson ajouté avec succes\n");
           }
            break;
        }
            
        case 0:
            printf("Au revoir !\n");
            sauvegarderPlaylist(p);
            vider_playlist(p);
            return;
        default:
            printf("Choix invalide !\n");
    }
}

Chanson* saisir_chanson_interactive(Playlist *p) {
    // À COMPLÉTER
    // Demander titre, artiste, durée+
            if(p == NULL){
                return NULL;
            }
            char titre[100];
            char artiste[50];
            int duree;
            int result;
            printf("Entrez le titre de la chanson\n");
            
            result = scanf(" %99[^\n]",titre);
            if(result == -1){
                printf("Erreur de saisie\n");
                return NULL;
            }
            printf("Entrez le nom de l'artiste\n");

            result = scanf(" %99[^\n]",artiste);
            if(result == -1){
                printf("Erreur de saisie\n");
                return NULL;
            }

              // --- Durée ---
    printf("Entrez la durée en secondes (60 = 1min, 120 = 2min, etc.) : ");
    result = scanf("%d", &duree);
    if(result != 1 || duree <= 0) {
        printf("Erreur de saisie de la durée\n");
        return NULL;
    }
            Chanson *son = creer_chanson(generer_id_unique(p),titre,artiste,duree);
            //if(son != NULL) printf("Son ajouté avec succes\n");
    return son;
}

void menu_tri(Playlist *p) {
    // À COMPLÉTER
    if(p == NULL || p->head == NULL || p->head->next == NULL){
        printf("Erreur");
        return;
    }

    int choix;
    do {
        printf("\nMENU TRI\n(tapez le chiffre correspondant à votre choix)\n");
        printf("1-Trier par titre \n");
        printf("2-Trier par artiste \n");
        printf("3-Trier par durée \n");
        printf("0-Retour au menu\n");
        scanf("%d",&choix);

        switch(choix){
            case 1:{
                trier_par_titre(p);
                printf("Trie effectué avec succes,voici un apercu de la playlist\n");
                afficher_playlist(p);
                pause_ecran();
                break;
            }
            case 2:{
                trier_par_artiste(p);
                printf("Trie effectué avec succes,voici un apercu de la playlist\n");
                afficher_playlist(p);
                pause_ecran();
                break;
            }
            case 3:{
                trier_par_duree(p,DECROISSANT);
                printf("Trie effectué avec succes,voici un apercu de la playlist\n");
                afficher_playlist(p);
                pause_ecran();
                break;
            }
            case 0:{
                afficher_menu();
                break;
            }
            default :
                printf("Choix incorrect\n");
                pause_ecran();
                break;
        }
    } while(choix != 0);
}

void menu_recherche(Playlist *p) {
    // À COMPLÉTER
    if(p == NULL || p->head == NULL) return;

    int choix;
    do {
        printf("\nMENU RECHERCHE\n(Utiliser le chiffres correspondant)\n");
        printf("1-Rechercher par id\n");
        printf("2-Rechercher par titre\n");
        printf("3-Rechercher par artiste\n");
        printf("0-Retour au menu\n");
        scanf("%d",&choix);

        switch(choix){
            case 1:{
                int id;
                printf("Entrez l'id de la chanson \n");
                scanf("%d",&id);
                Chanson *son = rechercher_par_id(p,id);
                if(son != NULL){
                    afficher_chanson(son,son->id);
                } else {
                    printf("Aucune chanson trouvée avec cet ID\n");
                }
                pause_ecran();
                break;
            }
            case 2:{
                char titre[100];
                printf("Entrez le titre de la chanson \n");
                scanf(" %99[^\n]",titre);
                Chanson *son = rechercher_par_titre(p,titre);
                if(son != NULL){
                    afficher_chanson(son,son->id);
                } else {
                    printf("Aucune chanson trouvée avec ce titre\n");
                }
                pause_ecran();
                break;
            }
            case 3:{
                char artiste[50];
                printf("Entrez le titre de la chanson \n");
                scanf(" %49[^\n]",artiste);
                rechercher_par_artiste(p,artiste);
                pause_ecran();
                break;
            }
            case 0:{
                afficher_menu();
                break;
            }
            default:
                printf("Choix incorrect\n");
                pause_ecran();
                break;
        }
    } while(choix != 0);
}

void afficher_bienvenue() {
    // À COMPLÉTER (joli message de bienvenue)
    printf("==========================================================================\n");
    printf("  Bienvenue sur votre lecteurs audio factice open source\nAmusez vous!  \n");
    printf("===========================================================================\n");
    pause_ecran();
}


void pause_ecran() {
    // À COMPLÉTER
    printf("\nAppuyez sur Entrée pour continuer...");
    while(getchar() != '\n');
    getchar();
}

/*int sauvegarder_playlist(Playlist *p, const char *nom_fichier) {
    // À COMPLÉTER (AVANCÉ : fichiers)
    return 0;
}

int charger_playlist(Playlist *p, const char *nom_fichier) {
    // À COMPLÉTER (AVANCÉ : fichiers)
    return 0;
}
*/

void effacer_ecran() {
    // À COMPLÉTER
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}