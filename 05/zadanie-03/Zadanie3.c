#include<stdio.h>

void warunki(int liczba){
    int temp=liczba;
    int suma=0;
    int iloczyn=1;
    int cyfra;
    
    if(liczba>=0){
        if(liczba/10==0){
            printf("Ta liczba spelnia oba warunki\n");
            return;
        }
    }

    while(temp>0){
        cyfra=temp%10;
        suma=suma+cyfra;
        iloczyn=iloczyn*cyfra;
        temp=temp/10;
    }
    if(suma==liczba||iloczyn==liczba){
        printf("Ta liczba spelnia jeden z warunkow\n");
    }
    else{
        printf("Ta liczba nie spelnia zadnego z warunkow\n");
    }
}

int main(){
    int liczba;
    printf("Podaj liczbe: ");
    scanf("%d",&liczba);
    warunki(liczba);
}