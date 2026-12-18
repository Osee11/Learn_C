/*## 7. `mktime()` - Créer un timestamp depuis une structure tm ⭐⭐

**Ce que ça fait :** L'inverse de `localtime()` - tu remplis une structure `struct tm` 
et ça te donne le timestamp correspondant

**Quand l'utiliser :** Pour créer des dates personnalisées, calculer des dates 
futures/passées, valider des dates

**Comment l'utiliser :**
```c
time_t mktime(struct tm *timeptr);
```

**Code expérimental :**

```c
*/
/*
gcc main.c -o m
./m
*/

/*
gemini...
Voici le rôle et l'utilisation de chacune de ces fonctions de la bibliothèque <time.h> en C. Elles permettent toutes de manipuler le temps, mais travaillent avec deux formats principaux :

Le temps brut (time_t) : Un grand nombre entier représentant le nombre de secondes écoulées depuis le 1er janvier 1970 (le Timestamp Unix).

Le temps décomposé (struct tm) : Une structure contenant des champs séparés pour l'année, le mois, le jour, l'heure, la minute, etc.

1. mktime : Convertir une structure vers le temps brut
Rôle : Elle prend une structure struct tm (temps décomposé) et la convertit en un time_t (nombre de secondes). Elle exprime ce temps selon le fuseau horaire local de votre machine.

Le "super-pouvoir" : Elle ajuste automatiquement les valeurs hors normes. Si vous lui passez un "32 janvier", elle le corrigera automatiquement en "1er février" et mettra à jour le reste de la structure. Elle remplit aussi automatiquement le jour de la semaine (tm_wday).

Utilisation : Utile quand vous demandez une date à un utilisateur (jour, mois, année) et que vous voulez calculer une date future ou stocker cette valeur sous forme de timestamp.
*/
#include <stdio.h>
#include <time.h>
#include <string.h>

int main() {
    struct tm date_custom;
    
    // ⚠️ Important : initialiser à zéro
    memset(&date_custom, 0, sizeof(struct tm));
    
    printf("=== Créer une date personnalisée ===\n");
    
    // Créer le 25 décembre 2026 à 18:00:00
    date_custom.tm_year = 2026 - 1900;  // Années depuis 1900
    date_custom.tm_mon = 12 - 1;        // Mois 0-11 (0=janvier)
    date_custom.tm_mday = 25;           // Jour du mois
    date_custom.tm_hour = 18;
    date_custom.tm_min = 0;
    date_custom.tm_sec = 0;
    date_custom.tm_isdst = -1;          // -1 = auto-détection heure d'été
    
    // Convertir en timestamp
    time_t timestamp = mktime(&date_custom);
    
    printf("Date créée : %s", ctime(&timestamp));
    printf("Timestamp : %ld\n", timestamp);
    
    printf("\n=== Calculer dans combien de jours c'est Noël ===\n");
    time_t maintenant = time(NULL);
    double secondes = difftime(timestamp, maintenant);
    int jourss = secondes / (60 * 60 * 24);
    printf("Noël 2026 dans %d jours\n", jourss);
    
    printf("\n=== Ajouter 10 jours à aujourd'hui ===\n");
    struct tm *info = localtime(&maintenant);
    info->tm_mday += 10;  // Ajouter 10 jours
    mktime(info);  // Normaliser (gère les débordements automatiquement!)
    
    char buffer[100];
    strftime(buffer, 100, "Dans 10 jours : %d/%m/%Y", info);
    printf("%s\n", buffer);
    
    printf("\n=== Créer le 35ème jour de janvier (débordement) ===\n");
    struct tm date_bizarre;
    memset(&date_bizarre, 0, sizeof(struct tm));
    date_bizarre.tm_year = 2026 - 1900;
    date_bizarre.tm_mon = 0;      // Janvier
    date_bizarre.tm_mday = 35;    // 35 janvier = impossible!
    date_bizarre.tm_isdst = -1;
    
    mktime(&date_bizarre);  // mktime() normalise automatiquement!
    
    strftime(buffer, 100, "35 janvier = %d %B %Y", &date_bizarre);
    printf("%s (normalisé automatiquement!)\n", buffer);
    
    printf("\n=== Calculer quel jour de la semaine ===\n");
    struct tm mon_anniv;
    memset(&mon_anniv, 0, sizeof(struct tm));
    
    mon_anniv.tm_year = 2026 - 1900;
    mon_anniv.tm_mon = 6 - 1;  // Juin
    mon_anniv.tm_mday = 15;
    mon_anniv.tm_isdst = -1;
    
    mktime(&mon_anniv);  // Calcule automatiquement tm_wday!
    
    // Déclaration correcte du tableau
    char *jours[] = {
        "Dimanche", 
        "Lundi", 
        "Mardi", 
        "Mercredi", 
        "Jeudi", 
        "Vendredi", 
        "Samedi"
    };
    
    // Utilisation correcte
    printf("Le 15 juin 2026 sera un %s\n", jours[mon_anniv.tm_wday]);
    return 0;
}
/*```

**Résultat attendu :**
```
=== Créer une date personnalisée ===
Date créée : Thu Dec 25 18:00:00 2026
Timestamp : 1798408800

=== Calculer dans combien de jours c'est Noël ===
Noël 2026 dans 328 jours

=== Ajouter 10 jours à aujourd'hui ===
Dans 10 jours : 09/02/2026

=== Créer le 35ème jour de janvier (débordement) ===
35 janvier = 04 February 2026 (normalisé automatiquement!)

=== Calculer quel jour de la semaine ===
Le 15 juin 2026 sera un Lundi
```

**Fonctionnalités magiques de mktime() :**

1. **Normalisation automatique** : 35 janvier → 4 février
2. **Calcul du jour de la semaine** : remplit automatiquement `tm_wday`
3. **Gestion de l'heure d'été** : si `tm_isdst = -1`
4. **Calculs de dates** : ajouter/soustraire des jours, mois, etc.

**Cas d'usage pratiques :**

```c
// Calculer "dans 3 mois"
struct tm *future = localtime(&maintenant);
future->tm_mon += 3;
mktime(future);

// Calculer "il y a 7 jours"
struct tm *passe = localtime(&maintenant);
passe->tm_mday -= 7;
mktime(passe);

// Trouver le dernier jour du mois
struct tm fin_mois = *localtime(&maintenant);
fin_mois.tm_mon += 1;  // Mois suivant
fin_mois.tm_mday = 0;  // Jour 0 = dernier jour du mois précédent
mktime(&fin_mois);
```

**⚠️ Important :**
- Toujours initialiser avec `memset()` ou mettre `tm_isdst = -1`
- `mktime()` modifie la structure passée en paramètre
- Retourne `-1` en cas d'erreur

---

Teste et dis-moi quand tu es prêt pour la dernière : `clock()` ! ⏰
*/