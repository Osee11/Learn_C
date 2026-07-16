/*
🔍 Valgrind — Détecteur de bugs mémoire

🧠 C'est quoi ?
Valgrind est un outil qui analyse ton programme et détecte automatiquement :
→ Fuites mémoire (malloc sans free)
→ Accès hors limites
→ Use after free
→ Double free
→ Mémoire non initialisée
🛠️ Installation et utilisation
# Installation
sudo apt install valgrind

# Utilisation
gcc -g programme.c -o programme   # -g pour les infos de debug
valgrind ./programme               # analyse basique
valgrind --leak-check=full ./programme  # analyse complète

📋 On va créer un programme avec des bugs intentionnels
*/
#include <stdio.h>
#include <stdlib.h>

void bug_fuite() {
    int *p = malloc(sizeof(int) * 10);
    p[0] = 42;
    // ❌ jamais free → fuite mémoire !
}

void bug_hors_limites() {
    int *p = malloc(sizeof(int) * 5);
    p[10] = 99;  // ❌ hors limites !
    free(p);
}

void bug_use_after_free() {
    int *p = malloc(sizeof(int));
    *p = 5;
    free(p);
    printf("%d\n", *p);  // ❌ use after free !
}

void bug_double_free() {
    int *p = malloc(sizeof(int));
    free(p);
    free(p);  // ❌ double free !
}

int main() {
    bug_fuite();
    // bug_hors_limites();
    // bug_use_after_free();
    // bug_double_free();
    return 0;
}
/*
Ce que Valgrind va afficher
==1234== HEAP SUMMARY:
==1234==   definitely lost: 40 bytes in 1 blocks
==1234==   at 0x...: malloc (in bug_fuite)
==1234==   by 0x...: main
Vérifier si Valgrind est disponibleVérifier si Valgrind est disponibleValgrind n'est pas disponible dans cet environnement — mais pas de souci ! 😄

💡 Ce que tu dois retenir
Compiler avec -g toujours pour le debug :
bashgcc -g -Wall -Wextra programme.c -o programme
Les 4 commandes Valgrind essentielles :
bash# Détecter les fuites
valgrind --leak-check=full ./programme

# Détecter les accès invalides
valgrind --track-origins=yes ./programme

# Rapport complet
valgrind --leak-check=full --show-leak-kinds=all ./programme

# Résumé rapide
valgrind --error-exitcode=1 ./programme
Les 4 bugs à éviter :
1. malloc sans free      → fuite mémoire
2. accès hors limites    → comportement indéfini
3. use after free        → crash
4. double free           → crash
*/