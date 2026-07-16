/*## 6. `strftime()` - Formater la date comme TU veux ⭐⭐⭐

**Ce que ça fait :** Permet de créer une chaîne de date/heure avec le format EXACT que tu veux (le plus flexible et le plus utilisé!)

**Quand l'utiliser :** Chaque fois que tu veux afficher une date dans un format spécifique (rapports, logs, interface utilisateur)

**Comment l'utiliser :**
```c
size_t strftime(char *str, size_t maxsize, const char *format, const struct tm *timeptr);
```

**Code expérimental :**

```c
*/
#include <stdio.h>
#include <time.h>

int main() {
    // Obtenir l'heure actuelle
    time_t maintenant = time(NULL);
    struct tm *info = localtime(&maintenant);
    
    char buffer[100];  // Buffer pour stocker le résultat
    
    printf("=== Formats courants ===\n");
    
    // Format 1 : Date française
    strftime(buffer, 100, "%d/%m/%Y", info);
    printf("Date FR : %s\n", buffer);
    
    // Format 2 : Heure complète
    strftime(buffer, 100, "%H:%M:%S", info);
    printf("Heure : %s\n", buffer);
    
    // Format 3 : Date et heure
    strftime(buffer, 100, "%d/%m/%Y à %H:%M:%S", info);
    printf("Complet : %s\n", buffer);
    
    // Format 4 : Nom du jour et du mois
    strftime(buffer, 100, "%A %d %B %Y", info);
    printf("Texte : %s\n", buffer);
    
    // Format 5 : Format ISO 8601 (standard international)
    strftime(buffer, 100, "%Y-%m-%d %H:%M:%S", info);
    printf("ISO : %s\n", buffer);
    
    // Format 6 : Format américain
    strftime(buffer, 100, "%m/%d/%Y %I:%M:%S %p", info);
    printf("US : %s\n", buffer);
    
    printf("\n=== Exemples pratiques ===\n");
    
    // Nom de fichier avec timestamp
    strftime(buffer, 100, "backup_%Y%m%d_%H%M%S.zip", info);
    printf("Fichier : %s\n", buffer);
    
    // Log format
    strftime(buffer, 100, "[%Y-%m-%d %H:%M:%S]", info);
    printf("Log : %s Événement déclenché\n", buffer);
    
    // Format court
    strftime(buffer, 100, "%d %b %y", info);
    printf("Court : %s\n", buffer);
    
    return 0;
}
/*```

**Résultat attendu :**
```
=== Formats courants ===
Date FR : 30/01/2026
Heure : 15:45:30
Complet : 30/01/2026 à 15:45:30
Texte : Friday 30 January 2026
ISO : 2026-01-30 15:45:30
US : 01/30/2026 03:45:30 PM

=== Exemples pratiques ===
Fichier : backup_20260130_154530.zip
Log : [2026-01-30 15:45:30] Événement déclenché
Court : 30 Jan 26
```

**Codes de format les plus utiles :**

| Code | Description | Exemple |
|------|-------------|---------|
| `%Y` | Année sur 4 chiffres | 2026 |
| `%y` | Année sur 2 chiffres | 26 |
| `%m` | Mois (01-12) | 01 |
| `%d` | Jour du mois (01-31) | 30 |
| `%H` | Heure 24h (00-23) | 15 |
| `%I` | Heure 12h (01-12) | 03 |
| `%M` | Minutes (00-59) | 45 |
| `%S` | Secondes (00-59) | 30 |
| `%p` | AM/PM | PM |
| `%A` | Nom du jour complet | Friday |
| `%a` | Nom du jour abrégé | Fri |
| `%B` | Nom du mois complet | January |
| `%b` | Nom du mois abrégé | Jan |
| `%%` | Symbole % | % |

**Points importants :**
- Le buffer doit être assez grand (100 caractères suffit généralement)
- Retourne le nombre de caractères écrits (0 si erreur)
- Les noms (jours, mois) dépendent de la locale du système

---

Teste ce code et dis-moi quand tu es prêt pour `mktime()` ! 🎨
*/
/*
gcc main.c -o m
./m
*/