#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100
#define ERROR -1
typedef struct Stack{
    long top;
    long data[MAX_SIZE];
}Stack;

void init_stack(Stack *pile);
bool push(Stack *pile,long value);
long pop(Stack *pile);
long peek(Stack *pile);
bool is_empty(Stack *pile);
bool is_full(Stack *pile);
void display_stack(Stack *pile);

int main(){
    Stack *pile = malloc(sizeof(Stack));
    init_stack(pile);
    push(pile,15);
    push(pile,17);
    push(pile,87);
    display_stack(pile);
    printf("\n%ld\n",peek(pile));
    
    long y = pop(pile);
    printf("\n%ld\n",y);
    display_stack(pile);
    free(pile);

}

void init_stack(Stack *pile){
    if(pile == NULL){
        printf("Pile inexistant\n");
        return;
    }
    pile->top = -1;
}
bool push(Stack *pile,long value){
    if(!is_full(pile)){
            pile->top++;

        printf("Top actuelle : %ld\n",pile->top);
        pile->data[pile->top] = value;
        return true;
    }
    return false;
}
long pop(Stack *pile){
    if(is_empty(pile)){
        printf("Pile vide\n");
        return ERROR;
    }else{
        long topp = pile->data[pile->top];
        pile->top--;
        return topp;
    }
}
long peek(Stack *pile){
    if(is_empty(pile)){
        printf("pile vide\n");
        return ERROR;
    }else{
        return pile->data[pile->top];
    }
}
bool is_empty(Stack *pile){
    if(pile->top == -1){
        return true;
    }else{
        return false;
    }
}
bool is_full(Stack *pile){
    if(pile->top >= (MAX_SIZE - 1)){
        return true;
    }else{
        return false;
    }
}
void display_stack(Stack *pile){
    if(is_empty(pile)){
        return;
    }
    for(long n = pile->top;n >= 0;n--){
        printf("%ld\n",pile->data[n]);
    }
    return;
}

