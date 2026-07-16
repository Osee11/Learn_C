#include <stdio.h>
#include <stdlib.h>

typedef struct 
{
    int *data;
    int taille;
    int capacite;
}Vector;

void init_vector(Vector *v);
void push_vector(Vector *v,int value);
int pop_vector(Vector *v);
void set_vector(Vector *v,int index,int value);
int get_vector(Vector* v,int index);
void print_vector(Vector *v);
void liberer_vector(Vector *v);

int main(){
    
    //init_vector(v);

    Vector v;
    init_vector(&v);
    /*push_vector(&v,20);
    push_vector(&v,55);
    push_vector(&v,450);*/

    for (size_t i = 0; i < 15; i++)
    {
        push_vector(&v,i*5);
    }
    
    print_vector(&v);
    liberer_vector(&v);
}
void init_vector(Vector *v){
    v->data = NULL;
    v->taille = 0;
    v->capacite = 0;
}
void push_vector(Vector* v,int value){
    if (v->taille >= v->capacite)
    {
        if (v->capacite == 0)
        {
            v->capacite = 1;
        }else{
            v->capacite *=2;
        }
        

        
    }
    int *nouveau = realloc(v->data,v->capacite * sizeof(int));
    if (nouveau == NULL)
    {
        printf("Erreur\n");
        return;
    }else{
        v->data = nouveau;
        v->data[v->taille] = value;
    }
    v->taille++;
    
    
}
int pop_vector(Vector *v){
    if (v == NULL || v->taille < 0)
    {
        printf("Erreur\n");
        return -1;
        
    }else
    {
        int donneSupp = v->data[v->taille-1];
        
        v->taille--;
        return donneSupp;
    }
    
    
    
}
void set_vector(Vector *v,int index,int value){
    if (v == NULL || v->taille <0)
    {
        printf("Erreur\n");
        return;
    }else{
        
        if (index >= 0 && index < v->taille)
    {
        v->data[index] = value;
    }else{
        printf("Erreur\n");
        return;
    }
    }
    
    
    
}
int get_vector(Vector* v,int index){
    if (v == NULL)
    {
        printf("Erreur\n");
        return -1;
    }else{
        if (index >= 0 && index< v->taille)
        {
            return v->data[index];
        }else{
            printf("Erreur\n");
            return -1;
        }
        
    }
    
    
    
}
void print_vector(Vector *v){
    printf("{");
    for (size_t i = 0; i < v->taille; i++)
    {
        printf("%d  ",v->data[i]);
    }
    
    printf("}\n");
    
}
void liberer_vector(Vector *v){
    free(v->data);
    v->data = NULL;
    v->taille = 0;
    v->capacite = 0;
    //printf("Liberer avec succes\n");
}