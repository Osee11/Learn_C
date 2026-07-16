#include <stdio.h>
#include <stdlib.h>

int add(int a,int b){return a+b;}
int sous(int a,int b){return a-b;}
int mul(int a, int b){return a*b;}
int divi(int a,int b){return b!=0 ?a/b :0;}

int calculer(int a,int b,int (*operation)(int,int)){
    return operation(a,b);
}
typedef int ((*operation_t)(int,int));

int main(){
    printf("%i\n",calculer(26,39,divi));
    printf("\n\n");
    operation_t operation = add;
    printf("%d\n",operation(26,58));

    printf("\n\n\n");
    int x;
    int y;

    printf("Entrez x\n");
    scanf("%d",&x);
    printf("Entrez y\n");
    scanf("%d",&y);

    printf("\n\tCalcul en cours...\t\n");
    char operateur[] = {'+','-','*','/'};
    operation_t op[] = {add,sous,mul,divi};


    for (size_t i = 0; i < 4; i++)
    {
        printf("%d %c %d = %d\n",x,operateur[i],y,calculer(x,y,op[i]));
    }
    

}