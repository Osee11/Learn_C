#ifndef CHAINE_H
#define CHAINE_H

typedef struct Produits{
    char nom[50];
    int prix;
    int stock;
    struct Produits *next;
}Produits;

typedef struct recette{
    int recette_ttl;
}recette;

typedef struct ventes{
    char nom_produits[50];
    int quantitee;
    int prix_unitaire;
    int np;//Net payer par le client
    char date[50];
    struct ventes *next;
}ventes;



void initProduit(Produits *p);
void init_recette(recette *r);
void init_vente(ventes *racine);
ventes* enregistrer_ventes(char *nom_produit,int prix,int quantite,char* date);//Enregistrer les infos de l'operation de vente
ventes *ajouter_ventes(ventes *racine,char *nom_produit,int prix,int quantite,char* date);//Ajouter un enregistrement de ventes a la liste racine
Produits* definir_produit(char *nom_produit,int prix,int stock);//Editer le nouveau produits,son nom,son prix et le stock initial
Produits *ajouter_produits(Produits *head,char *nom_produit,int prix,int stock);//Ajouter le produits a la liste des produits existants
Produits *enlever_produits_de_vente(Produits *head,char *nom);//Enlever le produit de la liste des produits en vente
Produits *vendre_un_produits(Produits *head,ventes **racine,recette *r,char *nom,int nbr_vente);//Effectuer une vente
void afficher_stocks(Produits *head);//liste tous les produits avec prix et quantité
int recette_total(recette *r);//total encaissé depuis ouverture
Produits* charger_produits(Produits *head,char *chemin);//Charger les produits existant
void charger_recette(recette *r,char *chemin);//charger recette depuis le debut
ventes* charger_Liste_ventes(ventes *racine,char *chemin);//charger la liste des ventes
void sauvegarder_produits(Produits *head,char *chemin);//sauvegarder les produits dans la db txt
void sauvegarder_recette(recette *r,char *chemin);//sauvegarder la nouvelle recette apres une nouvelle vente
void sauvegarder_Liste_ventes(ventes *racine,char *chemin);//sauvegarder la liste des ventes
void afficher_rapport(ventes *racine);

#endif
/*
AJOUTER   <nom> <prix> <quantite>   → ajouter/réapprovisionner un produit
VENDRE    <nom> <quantite>          → enregistre une vente, diminue le stock
STOCK                               → liste tous les produits avec prix et quantité
RECETTE                             → total encaissé depuis ouverture
RAPPORT                             → liste toutes les ventes de la journée
exit
*/
/*
produits.txt  →  nom|prix|quantite
ventes.txt    →  nom|quantite|prix_unitaire|date

%d/%m/%Y %H:%M"
*/