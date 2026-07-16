/*
 * IMPLÉMENTATION D'UNE PILE AVEC TABLEAU
 * 
 * Compilation : gcc stack_array.c -o stack
 * Exécution : ./stack
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 100

// ============================================================
// STRUCTURE
// ============================================================

typedef struct Stack {
    int data[MAX_SIZE];  // Tableau pour stocker les éléments
    int top;             // Index du sommet (-1 si vide)
} Stack;

typedef struct Charstack{
    char data[MAX_SIZE];
    int top;
}Charstack;

// ============================================================
// PROTOTYPES
// ============================================================

/**
 * Initialiser une pile vide
 */
void init_stack(Stack *s);
void init_charstack(Charstack *c);

/**
 * Vérifier si la pile est vide
 * Retourne true si vide, false sinon
 */
bool is_empty(Stack *s);
bool is_emptyCharstack(Charstack *c);

/**
 * Vérifier si la pile est pleine
 * Retourne true si pleine, false sinon
 */
bool is_full(Stack *s);
bool is_fullCharstack(Charstack *c);

/**
 * Empiler (ajouter) un élément au sommet
 * Retourne true si succès, false si pile pleine
 */
bool push(Stack *s, int value);
bool pushCharStack(Charstack *c,char value);

/**
 * Dépiler (retirer) l'élément du sommet
 * Retourne la valeur dépilée
 * Affiche une erreur si pile vide
 */
int pop(Stack *s);
char popCharStack(Charstack *c);

/**
 * Consulter le sommet sans retirer
 * Retourne la valeur du sommet
 * Affiche une erreur si pile vide
 */
int peek(Stack *s);
char peekCharstack(Charstack *c);

/**
 * Obtenir la taille de la pile
 * Retourne le nombre d'éléments
 */
int size(Stack *s);
int sizeCharstack(Charstack *c);

/**
 * Afficher le contenu de la pile
 */
void display_stack(Stack *s);
void display_CharStack(Charstack *c);

/**
 * Vider complètement la pile
 */
void clear_stack(Stack *s);
void clear_Charstack(Charstack *c);

/*
 * EXERCICE 2 : Vérifier si un nombre est un palindrome
 * 
 * 121 → true (se lit pareil à l'envers)
 * 123 → false
 */
bool is_palindrome(long n);
long InverserInt(long n);
Stack* decimalInBinaire(int decimal);
int stringToInt(char *string);
long stringToLong(char *string);
long InverserInt2(long n);


// ============================================================
// IMPLÉMENTATIONS - À COMPLÉTER !
// ============================================================

void init_stack(Stack *s) {
    // À COMPLÉTER
    // Initialise top à -1 (pile vide)
    s->top = -1;
}

void init_charstack(Charstack *c){
    c->top = -1;
}


bool is_empty(Stack *s) {
    // À COMPLÉTER
    // Retourne true si top == -1
    if(s->top == -1){
        return true;
    }else{
        return false;
    }
    
}

bool is_emptyCharstack(Charstack *c){
    if(c->top == -1){
        return true;
    }else{
        return false;
    }
}

bool is_full(Stack *s) {
    // À COMPLÉTER
    // Retourne true si top == MAX_SIZE - 1
    if(s->top == MAX_SIZE - 1){
        return true;
    }else{
        return false;
    }
    
}
bool is_fullCharstack(Charstack *c){
    if(c->top == MAX_SIZE - 1){
        return true;
    }else{
        return false;
    }
}

bool push(Stack *s, int value) {
    // À COMPLÉTER
    // 1. Vérifier si pile pleine avec is_full()
    // 2. Si pleine, afficher erreur et retourner false
    // 3. Incrémenter top
    // 4. Ajouter value à data[top]
    // 5. Retourner true
    if(is_full(s)){
        printf("Erreur,Pile pleine\n");
        return false;
    }else{
        s->top++;
        s->data[s->top] = value;
        return true;
    }
    
}

bool pushCharStack(Charstack *c,char value){
    if(is_fullCharstack(c)){
        return false;
    }else{
        c->top++;
        c->data[c->top] = value;
        return true;
    }
}

int pop(Stack *s) {
    // À COMPLÉTER
    // 1. Vérifier si pile vide avec is_empty()
    // 2. Si vide, afficher erreur et retourner -1 (ou exit)
    // 3. Sauvegarder data[top]
    // 4. Décrémenter top
    // 5. Retourner la valeur sauvegardée
    if(is_empty(s)){
        printf("Pile vide pop\n");
        return -1;
    }else{
        int top1 = s->data[s->top];
        s->top--;
        return top1;
    }
    
}

char popCharStack(Charstack *c){
    if(is_emptyCharstack(c)){
        printf("Pile vide\n");
        return '\0';
    }else{
        char topp = c->data[c->top];
        c->top--;
        return topp;
    }
}

int peek(Stack *s) {
    // À COMPLÉTER
    // 1. Vérifier si pile vide
    // 2. Si vide, afficher erreur et retourner -1
    // 3. Retourner data[top] SANS modifier top
    if(is_empty(s)){
        printf("Pile vide\n");
        return -1;
    }else{
        return s->data[s->top];
    }
}

char peekCharstack(Charstack *c){
    if(is_emptyCharstack(c)){
        printf("Pile vide");
        return '\0';
    }else{
        return c->data[c->top];
    }
}

int size(Stack *s) {
    // À COMPLÉTER
    // Retourner top + 1 (car top commence à -1)

    return s->top+1;
}

int sizeCharstack(Charstack *c){
    return c->top+1;
}


void display_stack(Stack *s) {
    // À COMPLÉTER
    // Afficher tous les éléments du sommet vers la base
    // Format suggéré :
    // Stack (3 elements):
    // [Top] 30
    //       20
    //       10 [Bottom]
    printf("Stack (%d elements):\n", size(s));
    // Parcourir de top vers 0
    for(int i = s->top; i >= 0; i--){
        if(i == size(s)-1){
            printf("[Top] %d\n",s->data[i]);
        }else if (i == 0){
            printf("      %d [Bottom]\n",s->data[i]);
        }else{
            printf("      %d\n",s->data[i]);
        }
    }
}

void display_CharStack(Charstack *c){
    //printf("CharStack (%d elements)\n\n",c->top+1);

    for(int i = c->top; i >= 0; i--){
       printf("%c",c->data[i]);
    }
    printf("\n");
}

void clear_stack(Stack *s) {
    // À COMPLÉTER
    // Réinitialiser top à -1
    if(is_empty(s)){
        printf("Deja vide\n");
        return;
    }else{
        s->top = -1;
    }
}

void clear_Charstack(Charstack *c){
    if(is_emptyCharstack(c)){
        printf("Pile deja vide\n");
    }else{
        c->top = -1;
    }
}

/*
*Inverser un nombre avec un algorithme pas mal mais inutilement compliqué
*/
long InverserInt(long n){
    Stack *pile = malloc(sizeof(Stack));
    if(pile == NULL) {
        return 0;
    }

    init_stack(pile);
    bool estNegatif = false;
    if(n < 0){
        n = -n;
        estNegatif = true;
    }
    int division = n;
    int reste;
    
    if(n == 0) {
        free(pile);
        return -1;
    }
    while (division != 0)
    {
        reste = division % 10;
        push(pile,reste);
        division = division / 10;
    }
    Stack *pile2 = malloc(sizeof(Stack));
    if(pile2 == NULL) {
        free(pile);
        return 0;
    }
    init_stack(pile2);
    
    
    while(!is_empty(pile)){
    push(pile2,pop(pile));
    
    }
    char buffer[200] = "";
int pos = 0;
while (!is_empty(pile2)) {
    pos += snprintf(buffer + pos, sizeof(buffer) - pos, "%d", pop(pile2));
}
    char *bs;
    long convertir = strtol(buffer,&bs,10);
    free(pile);
    free(pile2);
    if(estNegatif == false){
        return convertir;
    }else{
        return -convertir;
    }
    
    
}

/*
*Inverser un nombre avec une formule mathematique fiable
*long inverse = 0;
 *   while(n > 0){
*        inverse = (inverse * 10) + (n % 10);
 *       n/=10;
  *  }
*/
long InverserInt2(long n){
    long inverse = 0;
    while(n > 0){
        inverse = (inverse * 10) + (n % 10);
        n/=10;
    }
    return inverse;
}
bool is_palindrome(long n){
    if(n == InverserInt2(n)){
        return true;
    }else{
        return false;
    }
}

Stack* decimalInBinaire(int decimal){
    Stack *s = malloc(sizeof(Stack));
    if(s == NULL) {
        return NULL;
    }
    init_stack(s);
    int reste;
    if(decimal == 0){
        push(s,0);
    }else{
        while(decimal != 0){
        reste = decimal % 2;
        if(!is_full(s)){
            push(s,reste);
        }
        decimal = decimal / 2;
    }
    }
        //push(s,0);
    return s;
}
/*
    *Ne pas oublier de faire free() apres son utilisation
    */
Stack *copyPile(Stack *s){
    if(s == NULL ) return NULL;
    if(s->top < MAX_SIZE){
        Stack *s2Cpy = malloc(sizeof(Stack));
    if(s2Cpy == NULL) return NULL;
    init_stack(s2Cpy);
    for(int i = 0;i <= s->top; i++){
        s2Cpy->data[i] = s->data[i];
    }
    s2Cpy->top = s->top;
    return s2Cpy;
    }else{
        return NULL;
    }
    
}
char * PileToString(Stack *pile){
    if(pile == NULL || is_empty(pile)){
        char *vide = malloc(sizeof(char));//equivaut a malloc(1) car un char equivaut a 1
        vide[0] = '\0';
        return vide;
    }else{
        Stack *copy = copyPile(pile);

        if(copy == NULL) return NULL;
        int sizeBuffer = (copy->top + 1) * 12;
        char *buffer = malloc( sizeBuffer* sizeof(char));
        if(buffer == NULL){
             return NULL;
        }
        buffer[0] = '\0';
        int pos = 0;
        //int sizeBuffer = 200;
        while(!is_empty(copy)){
            pos+= snprintf(buffer + pos,sizeBuffer-pos,"%d",pop(copy));
        }
        free(copy);

        printf("Affichage du contenu de pile pour voir si la copie a vraiment marcher\n");
        display_stack(pile);
        return buffer;
    }
}

int stringToInt(char *string){
    return atoi(string);
}
long stringToLong(char *string){
    char *endptr;
long val = strtol(string, &endptr, 10);

if(*endptr != '\0'){
    printf("Erreur conversion\n");
    return -1;
}
return val;
}



// ============================================================
// FONCTION PRINCIPALE - TESTS
// ============================================================

int main() {
   
    Stack s;
    init_stack(&s);
    
    printf("=== TEST DE LA PILE AVEC TABLEAU ===\n\n");

    printf("Partie I\n");
    
    // TEST 1 : Vérifier pile vide
    printf("1. Pile vide ? %s\n", is_empty(&s) ? "Oui" : "Non");
    
    // TEST 2 : Push plusieurs éléments
    printf("\n2. Push 10, 20, 30:\n");
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    display_stack(&s);
    
    // TEST 3 : Peek
    printf("\n3. Peek (sans retirer) : %d\n", peek(&s));
    printf("Taille après peek : %d\n", size(&s));
    
    // TEST 4 : Pop
    printf("\n4. Pop : %d\n", pop(&s));
    display_stack(&s);
    
    // TEST 5 : Push jusqu'à remplir
    printf("\n5. Push 40, 50, 60:\n");
    push(&s, 40);
    push(&s, 50);
    push(&s, 60);
    display_stack(&s);
    
    // TEST 6 : Vider la pile
    printf("\n6. Vider la pile:\n");
    clear_stack(&s);
    printf("Pile vide ? %s\n", is_empty(&s) ? "Oui" : "Non");
    
    // TEST 7 : Erreur - Pop sur pile vide
    printf("\n7. Tentative de pop sur pile vide:\n");
    pop(&s);  // Doit afficher une erreur

    printf("\n\n\tPartie II\t\n\n");
    Charstack c;
    init_charstack(&c);
    //Verifier si Pile CharStack vide ou non ?

    printf("Pile vide %s\n",is_emptyCharstack(&c) ?  "Oui":"Non");
    popCharStack(&c);

    //Push de plusieurs char formations de HELLO
    printf("HELLO\n");
    printf("inversé devient\n");
    //printf("\n");
    pushCharStack(&c,'H');
    pushCharStack(&c,'E');
    pushCharStack(&c,'L');
    pushCharStack(&c,'L');
    pushCharStack(&c,'O');

    display_CharStack(&c);

    printf("Peek sans retirer CharStack %c\n",peekCharstack(&c));
    printf("Taille apres peek %d\n",sizeCharstack(&c));
    

    printf("Valeur retourné apres Pop %c\n",popCharStack(&c));
    printf("Taille apres Pop %d\n",sizeCharstack(&c));
    display_CharStack(&c);

    printf("Pusher o\n");
    pushCharStack(&c,'o');
    display_CharStack(&c);

    printf("Vider toute la pile\n");
    clear_Charstack(&c);
    display_CharStack(&c);

    printf("Tentative de pop sur une pile vide\n");
    popCharStack(&c);
    display_CharStack(&c);
    printf("\n");
    clear_Charstack(&c);
    printf("\n");
    display_CharStack(&c);

    printf("Partie III\n");
    printf("Voir si 264 est un palindrome ?\n%s\n",(is_palindrome(264))? "Oui":"Non");

    printf("Appuyez sur entrer pour continuer");
    getchar();
    printf("Entrez un nombre pour voir s'il est palindrome\n");
    int n2 = 0;
    scanf("%d",&n2);
    int z;
    while((z = getchar()) != '\n' && z != EOF);
    printf("%d est palindrome ?   %s\n",n2,(is_palindrome(n2)) ? "Oui":"Non");
    printf("\n");
    printf("%ld\n", InverserInt2(264));
    //printf("%d\n",n2);
    printf("\n");
    
    printf("Partie IV\n");
    printf("Convertir Decimale en Binaire\n");
    Stack *stack = decimalInBinaire(17);
    char *string = PileToString(stack);
    long resultat = stringToLong(string);
    
    printf("17 en binaire est egale a '%ld' \n",resultat);
    free(stack);
    free(string);
    printf("Appuyez sur entrer pour continuer");
    getchar();
    int nombre;
    printf("Essayez voir\nEntrez un nombre pour voir son Binaire\n");
    scanf("%d",&nombre);
    Stack *stack2 = decimalInBinaire(nombre);
    char *string2 = PileToString(stack2);
    printf("\n%s\n",string2);
    long result = stringToLong(string2);
    printf("%ld\n",result);
    free(stack2);
    free(string2);
    printf("Appuyez sur entrer pour continuer");
    int p;
    while ((p = getchar()) != '\n' && p != EOF);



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