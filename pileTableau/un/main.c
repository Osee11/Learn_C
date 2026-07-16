/*
 * IMPLÉMENTATION D'UNE PILE AVEC TABLEAU
 * 
 * Compilation : gcc stack_array.c -o stack
 * Exécution : ./stack
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

// ============================================================
// STRUCTURE
// ============================================================

typedef struct Stack {
    int data[MAX_SIZE];
    int top;
} Stack;

// ============================================================
// PROTOTYPES
// ============================================================

void init_stack(Stack *s);

bool is_empty(Stack *s);

bool is_full(Stack *s);

bool push(Stack *s, int value);

int pop(Stack *s);

int peek(Stack *s);

int size(Stack *s);

void display_stack(Stack *s);

void clear_stack(Stack *s);

// ============================================================
// IMPLÉMENTATIONS - À COMPLÉTER !
// ============================================================

void init_stack(Stack *s) {
    s->top = -1;
}

bool is_empty(Stack *s) {
    if(s->top == -1){
        return true;
    }else{
        return false;
    }
}

bool is_full(Stack *s) {
    if(s->top == MAX_SIZE-1){
        return true;
    }else{
        return false;
    }
}

bool push(Stack *s, int value) {
    if(is_full(s)){
        //printf("Pile pleine\n");
        return false;
    }else{
        s->top++;
        s->data[s->top] = value;
        return true;
    }
}

int pop(Stack *s) {
    if(is_empty(s)){
        printf("Pile deja vide");
        return -1;
    }else{
        int topp = s->data[s->top];
        s->top--;
        return topp;
    }
}

int peek(Stack *s) {
    if(is_empty(s)){
        return -1;
    }else{
        return s->data[s->top];
    }
    
}

int size(Stack *s) {
    return s->top + 1;
}

void display_stack(Stack *s) {
    printf("Stack (%d élements)\n\n",s->top+1);

    for(int i = size(s)-1;i >= 0; i--){
        if(i == s->top){
            printf("[Top] %d\n",s->data[i]);
        }else if(i == 0){
            printf("      %d [Bottom]\n",s->data[i]);
        }else{
            printf("      %d\n",s->data[i]);
        }
    }
}

void clear_stack(Stack *s) {
    s->top = -1;
}

// ============================================================
// FONCTION PRINCIPALE - TESTS
// ============================================================

int main() {
    Stack s;
    init_stack(&s);
    
    printf("=== TEST DE LA PILE AVEC TABLEAU ===\n\n");
    
    printf("1. Pile vide ? %s\n", is_empty(&s) ? "Oui" : "Non");
    
    printf("\n2. Push 10, 20, 30:\n");
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    display_stack(&s);
    
    printf("\n3. Peek (sans retirer) : %d\n", peek(&s));
    printf("Taille après peek : %d\n", size(&s));
    
    printf("\n4. Pop : %d\n", pop(&s));
    display_stack(&s);
    
    printf("\n5. Push 40, 50, 60:\n");
    push(&s, 40);
    push(&s, 50);
    push(&s, 60);
    display_stack(&s);
    
    printf("\n6. Vider la pile:\n");
    clear_stack(&s);
    printf("Pile vide ? %s\n", is_empty(&s) ? "Oui" : "Non");
    
    printf("\n7. Tentative de pop sur pile vide:\n");
    pop(&s);
    
    printf("\n=== FIN DES TESTS ===\n");
    
    return 0;
}

// ============================================================
// EXERCICES SUPPLÉMENTAIRES (Après avoir réussi les tests)
// ============================================================

/*
 * EXERCICE 1 : Inverser une chaîne de caractères
 * 
 * Utilise une pile pour inverser "HELLO" → "OLLEH"
 * 
 * char* reverse_string(char *str);
 */

/*
 * EXERCICE 2 : Vérifier si un nombre est un palindrome
 * 
 * 121 → true (se lit pareil à l'envers)
 * 123 → false
 * 
 * bool is_palindrome(int n);
 */

/*
 * EXERCICE 3 : Convertir décimal en binaire
 * 
 * 10 → "1010"
 * Utilise une pile pour stocker les restes
 * 
 * void decimal_to_binary(int n);
 */