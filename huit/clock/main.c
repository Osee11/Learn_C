/*## 8. `clock()` - Mesurer le temps CPU du programme ⭐

**Ce que ça fait :** Mesure le temps CPU (processeur) utilisé par ton programme, utile pour mesurer les performances

**Quand l'utiliser :** Pour chronométrer des portions de code, optimiser des algorithmes, benchmarking

**Comment l'utiliser :**
```c
clock_t clock(void);
```

**Code expérimental :**

```c
*/
/*
gcc main.c -o m
./m
*/
#include <stdio.h>
#include <time.h>

int main() {
    printf("=== Mesurer le temps d'exécution ===\n\n");
    
    // Démarrer le chronomètre
    clock_t debut = clock();
    
    // Code à mesurer : calcul long
    printf("Calcul en cours...\n");
    long somme = 0;
    for (long i = 0; i < 100000000; i++) {
        somme += i;
    }
    
    // Arrêter le chronomètre
    clock_t fin = clock();
    
    // Calculer le temps écoulé
    double temps_cpu = (double)(fin - debut) / CLOCKS_PER_SEC;
    
    printf("Résultat : %ld\n", somme);
    printf("Temps CPU : %.3f secondes\n", temps_cpu);
    printf("Cycles CPU : %ld\n", fin - debut);
    
    printf("\n=== Comparer deux algorithmes ===\n\n");
    
    // Algorithme 1 : Multiplication
    clock_t t1 = clock();
    long result1 = 0;
    for (int i = 0; i < 10000000; i++) {
        result1 = i * 2;
    }
    clock_t t2 = clock();
    double temps1 = (double)(t2 - t1) / CLOCKS_PER_SEC;
    printf("Algo 1 (multiplication) : %.4f sec\n", temps1);
    
    // Algorithme 2 : Addition
    clock_t t3 = clock();
    long result2 = 0;
    for (int i = 0; i < 10000000; i++) {
        result2 = i + i;
    }
    clock_t t4 = clock();
    double temps2 = (double)(t4 - t3) / CLOCKS_PER_SEC;
    printf("Algo 2 (addition) : %.4f sec\n", temps2);
    
    if (temps1 < temps2) {
        printf("→ Multiplication plus rapide!\n");
    } else {
        printf("→ Addition plus rapide!\n");
    }
    
    printf("\n=== Mesurer plusieurs étapes ===\n\n");
    
    clock_t etape1 = clock();
    printf("Étape 1 : Initialisation...\n");
    int tableau[1000000];
    for (int i = 0; i < 1000000; i++) {
        tableau[i] = i;
    }
    
    clock_t etape2 = clock();
    printf("Étape 2 : Calculs...\n");
    long total = 0;
    for (int i = 0; i < 1000000; i++) {
        total += tableau[i];
    }
    
    clock_t etape3 = clock();
    printf("Étape 3 : Nettoyage...\n");
    for (int i = 0; i < 1000000; i++) {
        tableau[i] = 0;
    }
    
    clock_t etape4 = clock();
    
    printf("\nRésumé des temps :\n");
    printf("  Initialisation : %.4f sec\n", 
           (double)(etape2 - etape1) / CLOCKS_PER_SEC);
    printf("  Calculs        : %.4f sec\n", 
           (double)(etape3 - etape2) / CLOCKS_PER_SEC);
    printf("  Nettoyage      : %.4f sec\n", 
           (double)(etape4 - etape3) / CLOCKS_PER_SEC);
    printf("  TOTAL          : %.4f sec\n", 
           (double)(etape4 - etape1) / CLOCKS_PER_SEC);
    
    return 0;
}
/*```

**Résultat attendu :**
```
=== Mesurer le temps d'exécution ===

Calcul en cours...
Résultat : 4999999950000000
Temps CPU : 0.234 secondes
Cycles CPU : 234000

=== Comparer deux algorithmes ===

Algo 1 (multiplication) : 0.0156 sec
Algo 2 (addition) : 0.0152 sec
→ Addition plus rapide!

=== Mesurer plusieurs étapes ===

Étape 1 : Initialisation...
Étape 2 : Calculs...
Étape 3 : Nettoyage...

Résumé des temps :
  Initialisation : 0.0023 sec
  Calculs        : 0.0015 sec
  Nettoyage      : 0.0018 sec
  TOTAL          : 0.0056 sec
```

**Points importants :**

| Élément | Description |
|---------|-------------|
| `clock_t` | Type pour stocker les cycles CPU |
| `CLOCKS_PER_SEC` | Constante = nombre de cycles par seconde |
| Formule temps | `(fin - debut) / CLOCKS_PER_SEC` |
| Type de temps | Temps **CPU**, pas temps réel (sleep ne compte pas) |

**Différence clock() vs time() :**

```c
// time() = temps réel écoulé
time_t t1 = time(NULL);
sleep(2);  // Attend 2 secondes
time_t t2 = time(NULL);
printf("Temps réel : %ld sec\n", t2 - t1);  // → 2 secondes

// clock() = temps CPU utilisé
clock_t c1 = clock();
sleep(2);  // N'utilise PAS le CPU
clock_t c2 = clock();
printf("Temps CPU : %.3f sec\n", 
       (double)(c2 - c1) / CLOCKS_PER_SEC);  // → ~0 secondes !
```

---

## 🎉 Félicitations ! Tu connais maintenant les 3 fonctions essentielles !

**Récap des 3 stars :**
1. ⭐⭐⭐ `strftime()` - Formater les dates comme tu veux
2. ⭐⭐ `mktime()` - Créer des timestamps personnalisés
3. ⭐ `clock()` - Mesurer les performances

**Besoin d'une pause ou tu veux qu'on fasse un mini-projet pratique pour tout mettre en pratique ?** 🚀
*/