// interp.c - Un interpréteur simple
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure pour variables
typedef struct {
    char name[50];
    int value;
} Variable;

// Fonction "print" simplifiée
void execute_print(char* text) {
    printf("%s\n", text);
}

// Analyseur syntaxique basique
void parse_line(char* line) {
    if (strncmp(line, "print ", 6) == 0) {
        execute_print(line + 6);
    }
    // ... autres commandes
}

int main() {
    char code[][100] = {
        "print 'Hello World'",
        "x = 10",
        "print x"
    };
    
    for (int i = 0; i < 3; i++) {
        parse_line(code[i]);
    }
    return 0;
}